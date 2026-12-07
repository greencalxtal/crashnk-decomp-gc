#!/usr/bin/env python3
"""MSL runtime transfer probe: compile doldecomp MSL/Runtime sources with our
mwcc and search the retail GCNE7D DOL+REL split objects for byte-identical
(relocation-masked) functions.

Usage:
    python3 scripts/msl_transfer.py --repo /tmp/opencode/mkdd [--filter Runtime]
        [--compiler GC/2.7] [--out build/f2/msl]

- Sources are staged into build/f2/msl_src/ + build/f2/msl_inc/ because wibo
  cannot access paths outside the project directory.
- Retail bytes are read from build/GCNE7D/obj/*.o (DOL) and
  build/GCNE7D/main_rel/obj/*.o (REL); both are dtk split objects that keep
  intra-unit cross-references as relocations, so both sides are word-masked
  before comparison (same rule as scripts/mwcc_sweep.py).
- Outputs: <out>/results.json, <out>/summary.tsv.
"""

import argparse
import json
import re
import shutil
import struct
import subprocess
import sys
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent

# ---------------------------------------------------------------------------
# Flag variants (docs/TOOLCHAIN.md + doldecomp/mkdd configure.py)
# ---------------------------------------------------------------------------

BASE = ("-O4,p -fp hardware -Cpp_exceptions off -RTTI off -fp_contract on "
        "-enum int -proc gekko -nodefaults -align powerpc -use_lmw_stmw on "
        "-gccinc -common off -DNDEBUG=1 -c")

VARIANTS = {
    "runtime": f"{BASE} -inline auto -str reuse,pool,readonly",          # ours
    "mkdd_runtime": f"{BASE} -inline auto,deferred -str readonly",       # mkdd Runtime lib
    "mslc_o0": f"{BASE} -inline auto,deferred -str pool "                # mkdd MSL_C lib
               "-opt level=0,peephole,schedule,nospace -inline off -sym on",
    "cpp_eh": f"{BASE} -inline auto,deferred -str readonly -Cpp_exceptions on",
    # doldecomp/melee MSL_C libc flags (str pool,readonly, inline deferred,auto)
    "melee_libc": f"{BASE} -nowraplines -inline deferred,auto -str pool,readonly",
}
VARIANT_ORDER = ["runtime", "mkdd_runtime", "mslc_o0", "cpp_eh"]

# ---------------------------------------------------------------------------
# Minimal ELF32 big-endian reader
# ---------------------------------------------------------------------------

SHT_SYMTAB, SHT_RELA, SHT_NOBITS = 2, 4, 8
STT_FUNC = 2
REL24 = 3


def mask_for_rtype(rtype: int) -> int:
    if rtype == REL24:
        return 0xFC000003
    return 0xFFFF0000  # 16-bit halves / SDA21: mask the whole containing word


class Elf:
    def __init__(self, data: bytes):
        assert data[:4] == b"\x7fELF" and data[4] == 1 and data[5] == 2, "not ELF32 BE"
        self.data = data
        (self.e_shoff,) = struct.unpack_from(">I", data, 0x20)
        (self.e_shentsize,) = struct.unpack_from(">H", data, 0x2E)
        (self.e_shnum,) = struct.unpack_from(">H", data, 0x30)
        (self.e_shstrndx,) = struct.unpack_from(">H", data, 0x32)
        self.sections = []
        for i in range(self.e_shnum):
            off = self.e_shoff + i * self.e_shentsize
            (name, styp, flags, addr, offset, size, link, info,
             _, _) = struct.unpack_from(">IIIIIIIIII", data, off)
            self.sections.append(dict(name=name, type=styp, flags=flags,
                                      addr=addr, offset=offset, size=size,
                                      link=link, info=info))
        shstr = self.sections[self.e_shstrndx]
        names = self.sec_data(shstr)
        for s in self.sections:
            end = names.index(b"\0", s["name"])
            s["sname"] = names[s["name"]:end].decode()

    def sec(self, sname: str):
        for s in self.sections:
            if s["sname"] == sname:
                return s
        return None

    def sec_data(self, s):
        if s is None or s["type"] == SHT_NOBITS or s["size"] == 0:
            return b""
        return self.data[s["offset"]:s["offset"] + s["size"]]

    def symbols(self):
        for s in self.sections:
            if s["type"] != SHT_SYMTAB:
                continue
            strdata = self.sec_data(self.sections[s["link"]])
            d = self.sec_data(s)
            for i in range(0, len(d), 16):
                name, value, size, info, other, shndx = struct.unpack_from(">IIIBBH", d, i)
                end = strdata.index(b"\0", name)
                yield dict(name=strdata[name:end].decode(), value=value,
                           size=size, type=info & 0xF, bind=info >> 4,
                           shndx=shndx)

    def relas(self, sec_idx: int) -> dict:
        """{word_offset: mask} for relocations targeting section sec_idx."""
        out = {}
        for s in self.sections:
            if s["type"] != SHT_RELA or s["info"] != sec_idx:
                continue
            d = self.sec_data(s)
            for i in range(0, len(d), 12):
                r_off, r_info, _ = struct.unpack_from(">IIi", d, i)
                m = mask_for_rtype(r_info & 0xFF)
                w = r_off & ~3
                out[w] = out.get(w, 0xFFFFFFFF) & m
        return out


def extract_functions(obj_path: Path):
    """[{name, size, data, masks}] for every FUNC symbol in .init/.text."""
    elf = Elf(obj_path.read_bytes())
    funcs = []
    for sname in (".init", ".text"):
        s = elf.sec(sname)
        if s is None or s["size"] == 0:
            continue
        sec_idx = elf.sections.index(s)
        data = elf.sec_data(s)
        relas = elf.relas(sec_idx)
        for sym in elf.symbols():
            if (sym["type"] != STT_FUNC or sym["size"] == 0
                    or sym["shndx"] != sec_idx):
                continue
            b = data[sym["value"]:sym["value"] + sym["size"]]
            if len(b) != sym["size"]:
                continue
            masks = {}
            for w, m in relas.items():
                if sym["value"] <= w < sym["value"] + sym["size"]:
                    masks[w - sym["value"]] = m
            funcs.append(dict(name=sym["name"], size=sym["size"],
                              data=b, masks=masks))
    return funcs


# ---------------------------------------------------------------------------
# Retail blobs (dtk split objects, read-only)
# ---------------------------------------------------------------------------

UNIT_RX = re.compile(r"auto_\d+_([0-9A-Fa-f]+)_(\w+)\.o$")


def load_retail(unit_dirs):
    blobs = []
    for module, d in unit_dirs:
        for p in sorted(Path(d).glob("auto_*.o")):
            m = UNIT_RX.match(p.name)
            if not m or m.group(2) not in ("init", "text"):
                continue
            base = int(m.group(1), 16)
            elf = Elf(p.read_bytes())
            sname = "." + m.group(2)
            s = elf.sec(sname)
            if s is None or s["size"] == 0:
                continue
            data = elf.sec_data(s)
            relas = elf.relas(elf.sections.index(s))
            masks = {w // 4: v for w, v in relas.items()}
            n = len(data) // 4
            freq = Counter(struct.unpack_from(">I", data, i)[0]
                           for i in range(0, n * 4, 4))
            blobs.append(dict(module=module, name=p.name, base=base,
                              data=data, masks=masks, freq=freq,
                              words=n))
    return blobs


def search_blob(blob, fdata, fmasks):
    """yield start offsets (bytes, blob-relative) of masked full matches."""
    nfunc = len(fdata)
    if nfunc == 0 or nfunc > len(blob["data"]):
        return
    anchors = []
    for i in range(nfunc // 4):
        if i in fmasks:
            continue
        c = blob["freq"].get(struct.unpack_from(">I", fdata, i * 4)[0], 0)
        if c:
            anchors.append((c, i))
    if not anchors:
        return
    anchors.sort()
    _, ai = anchors[0]
    aw = fdata[ai * 4:ai * 4 + 4]
    nwords = nfunc // 4
    pos = 0
    while True:
        pos = blob["data"].find(aw, pos)
        if pos < 0:
            return
        start = pos - ai * 4
        pos += 4
        if start < 0 or start % 4 or start + nfunc > len(blob["data"]):
            continue
        w0 = start // 4
        ok = True
        for i in range(nwords):
            m = fmasks.get(i, 0xFFFFFFFF) & blob["masks"].get(w0 + i, 0xFFFFFFFF)
            a = struct.unpack_from(">I", fdata, i * 4)[0]
            b = struct.unpack_from(">I", blob["data"], start + i * 4)[0]
            if (a & m) != (b & m):
                ok = False
                break
        if ok:
            yield start


# ---------------------------------------------------------------------------
# Attribution helpers
# ---------------------------------------------------------------------------

SYMBOL_RX = re.compile(
    r"^(\S+)\s*=\s*\.(\w+):0x([0-9A-Fa-f]+);.*?type:function size:0x([0-9A-Fa-f]+)")


def load_symbols(path: Path):
    """[(addr, size, section, name)] for type:function entries."""
    out = []
    if not path.is_file():
        return out
    for line in path.read_text().splitlines():
        m = SYMBOL_RX.match(line)
        if m:
            out.append((int(m.group(3), 16), int(m.group(4), 16),
                        "." + m.group(2), m.group(1)))
    return out


def find_function(symbols, addr):
    best = None
    for a, size, sec, name in symbols:
        if a <= addr < a + size:
            if best is None or size < best[1]:
                best = (a, size, sec, name)
    return best


# ---------------------------------------------------------------------------
# Main
# ---------------------------------------------------------------------------

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--repo", default="/tmp/opencode/mkdd")
    ap.add_argument("--srcdir", default="libs/PowerPC_EABI_Support/src")
    ap.add_argument("--include", nargs="*",
                    default=["include", "libs/PowerPC_EABI_Support/include"])
    ap.add_argument("--compiler", default="GC/2.7")
    ap.add_argument("--filter", default=None)
    ap.add_argument("--out", default="build/f2/msl")
    args = ap.parse_args()

    os_chdir = ROOT
    import os
    os.chdir(os_chdir)

    outdir = Path(args.out)
    srcdir = outdir / "src"
    incdir = outdir / "inc"
    outdir.mkdir(parents=True, exist_ok=True)
    if not (srcdir / "staged").exists():
        if (srcdir / "tree").exists():
            shutil.rmtree(srcdir / "tree")
        shutil.copytree(Path(args.repo) / args.srcdir, srcdir / "tree")
        (srcdir / "staged").touch()
        for i, inc in enumerate(args.include):
            dst = incdir / f"inc{i}"
            if dst.exists():
                shutil.rmtree(dst)
            shutil.copytree(Path(args.repo) / inc, dst)
    incflags = [f"-i {incdir / f'inc{i}'}" for i in range(len(args.include))]

    exe = Path("build/compilers") / args.compiler / "mwcceppc.exe"
    wibo = "build/tools/wibo"

    files = sorted(p for p in (srcdir / "tree").rglob("*")
                   if p.suffix in (".c", ".cp", ".cpp", ".C"))
    if args.filter:
        files = [p for p in files if args.filter in str(p.relative_to(srcdir / "tree"))]

    print(f"compiling {len(files)} sources with {args.compiler}...", file=sys.stderr)
    blobs = load_retail([("dol", "build/GCNE7D/obj"),
                         ("rel", "build/GCNE7D/main_rel/obj")])
    print(f"retail: {len(blobs)} code blobs, "
          f"{sum(len(b['data']) for b in blobs) // 1024} KiB", file=sys.stderr)

    dol_syms = load_symbols(Path("config/GCNE7D/symbols.txt"))
    rel_syms = load_symbols(Path("config/GCNE7D/symbols_rel.txt"))

    results = []
    for p in files:
        rel = p.relative_to(srcdir / "tree").as_posix()
        best = None
        for variant in VARIANT_ORDER:
            flags = (VARIANTS[variant] + " " + " ".join(incflags)).split()
            of = outdir / "obj" / (p.stem + "_" + variant + ".o")
            of.parent.mkdir(parents=True, exist_ok=True)
            r = subprocess.run([wibo, str(exe), *flags, str(p), "-o", str(of)],
                               capture_output=True, text=True)
            if r.returncode != 0:
                continue
            try:
                funcs = extract_functions(of)
            except Exception as e:
                print(f"  parse fail {rel}: {e}", file=sys.stderr)
                continue
            fmatches = []
            for f in funcs:
                hits = []
                for b in blobs:
                    for start in search_blob(b, f["data"], f["masks"]):
                        hits.append(dict(module=b["module"], addr=b["base"] + start,
                                         blob=b["name"]))
                if hits:
                    fmatches.append(dict(name=f["name"], size=f["size"], hits=hits))
            score = len(fmatches)
            if best is None or score > best["score"]:
                best = dict(file=rel, variant=variant, score=score,
                            n_funcs=len(funcs), funcs=fmatches,
                            errors=[l for l in r.stderr.splitlines() if "error" in l.lower()][:3])
        if best is None:
            best = dict(file=rel, variant=None, score=0, n_funcs=0, funcs=[],
                        errors=["compile failed (all variants)"])
            print(f"FAIL {rel}", file=sys.stderr)
        results.append(best)
        print(f"{best['file']:58s} {str(best['variant']):13s} "
              f"{best['score']}/{best['n_funcs']}", file=sys.stderr)

    (outdir / "results.json").write_text(json.dumps(results, indent=1))

    with (outdir / "summary.tsv").open("w") as fh:
        fh.write("file\tvariant\tmatched\ttotal\n")
        for res in results:
            fh.write(f"{res['file']}\t{res['variant']}\t{res['score']}\t{res['n_funcs']}\n")

    # unique retail matches
    uniq = {}
    for res in results:
        for f in res["funcs"]:
            for h in f["hits"]:
                key = (h["module"], h["addr"])
                if key not in uniq:
                    uniq[key] = (res["file"], f["name"], f["size"])
    (outdir / "unique_matches.tsv").open("w").write(
        "module\taddr\tsource_file\tfunction_name\tsize\n" +
        "".join(f"{m}\t{a:#x}\t{s[0]}\t{s[1]}\t{s[2]}\n"
                for (m, a), s in sorted(uniq.items())))

    print(json.dumps(dict(files=len(results),
                          total_funcs=sum(r["n_funcs"] for r in results),
                          matched_funcs=sum(r["score"] for r in results),
                          unique_retail_addrs=len(uniq)), indent=1))


if __name__ == "__main__":
    main()
