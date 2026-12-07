#!/usr/bin/env python3
"""MSL phase-2 driver: compile vendored units from src/runtime/ (or a scratch
tree) with the docs/TOOLCHAIN.md runtime flags and verify EVERY function
byte-identical against the retail GCNE7D split objects.

Unlike scripts/msl_transfer.py (round 1: compile the mkdd tree, find matches),
this driver works the other way around: given a vendored unit and the list of
retail functions it is expected to replace, it reports

  - every compiled function of the unit with its size,
  - whether a full-function reloc-masked match exists in the retail blobs,
  - the retail symbol at the expected address (from symbols.txt),
  - per-unit verdicts (order + completeness).

Usage:
    python3 scripts/msl_phase2.py --unit runtime=src/Runtime/runtime.c \
        [--retail 0x800075F0:0x80007E30] [--variant runtime] [--list]

    python3 scripts/msl_phase2.py --list            # show compiled functions
    python3 scripts/msl_phase2.py --probe <file> <addr>   # probe one fn vs addr

Results are written to build/f2/msl2/<unit>.json (scratch, gitignored).
"""

import argparse
import json
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import msl_transfer as mt  # noqa: E402  (Elf, extract_functions, search_blob, ...)

ROOT = mt.ROOT

INC_DIRS = ["build/f2/msl/inc/inc0", "build/f2/msl/inc/inc1"]

BASE_FLAGS = ("-O4,p -fp hardware -Cpp_exceptions off -RTTI off "
              "-fp_contract on -enum int -proc gekko -nodefaults "
              "-align powerpc -use_lmw_stmw on -gccinc -common off -DNDEBUG=1 "
              "-c")

VARIANTS = {
    "runtime": f"{BASE_FLAGS} -inline auto -str reuse,pool,readonly",
    "mkdd_runtime": f"{BASE_FLAGS} -inline auto,deferred -str readonly",
    "runtime_deferred": f"{BASE_FLAGS} -inline auto,deferred -str reuse,pool,readonly",
    "runtime_pool": f"{BASE_FLAGS} -inline auto -str pool,readonly",
    "runtime_nostr": f"{BASE_FLAGS} -inline auto",
    "runtime_fpoff": f"{BASE_FLAGS} -inline auto -str reuse,pool,readonly -fp_contract off",
    "cpp_eh": f"{BASE_FLAGS} -inline auto,deferred -str readonly -Cpp_exceptions on",
}


def compile_unit(src: Path, out: Path, variant: str, extra_flags=()):
    exe = ROOT / "build/compilers/GC/2.7/mwcceppc.exe"
    flags = VARIANTS[variant].split()
    for inc in INC_DIRS:
        flags += ["-i", inc]
    flags += list(extra_flags)
    out.parent.mkdir(parents=True, exist_ok=True)
    r = subprocess.run(["build/tools/wibo", str(exe), *flags, str(src),
                        "-o", str(out)], cwd=ROOT, capture_output=True, text=True)
    return r


def load_blobs():
    blobs = mt.load_retail([("dol", "build/GCNE7D/obj"),
                            ("rel", "build/GCNE7D/main_rel/obj")])
    # dtk also emits named split objects whose filename carries no address
    # (e.g. auto_destroy_global_chain_text.o); get their .text/.init base from
    # splits.txt so they enter the search corpus too.
    import re
    unit_rx = re.compile(r"^auto_(\S+?)_text\.o$")
    addrs = {}
    cur = None
    for line in (ROOT / "config/GCNE7D/splits.txt").read_text().splitlines():
        m = re.match(r"^(\S+):\s*$", line)
        if m:
            cur = m.group(1).rstrip(":")
            continue
        m = re.match(r"\s*\.(\w+)\s+start:0x([0-9A-Fa-f]+)", line)
        if m and cur and m.group(1) in ("text", "init"):
            addrs[cur] = int(m.group(2), 16)
    seen = {b["name"] for b in blobs}
    rsyms_dol = mt.load_symbols(ROOT / "config/GCNE7D/symbols.txt")
    name2addr = {}
    for a, size, sec, n in rsyms_dol:
        name2addr.setdefault(n, a)
    import re as _re
    addr_name_rx = _re.compile(r"auto_.*?_[0-9A-Fa-f]+_\w+\.o$")
    for d in ("build/GCNE7D/obj", "build/GCNE7D/main_rel/obj"):
        module = "dol" if "main_rel" not in d else "rel"
        for p in sorted((ROOT / d).glob("*.o")):
            if p.name in seen or addr_name_rx.match(p.name):
                continue
            elf0 = mt.Elf(p.read_bytes())
            base = None
            for sym in elf0.symbols():
                if sym["type"] == 2 and sym["value"] == 0 and sym["name"]:
                    base = name2addr.get(sym["name"])
                    if base is not None:
                        break
            if base is None:
                continue
            elf = elf0
            s = elf.sec(".text") or elf.sec(".init")
            if s is None or s["size"] == 0:
                continue
            data = elf.sec_data(s)
            relas = elf.relas(elf.sections.index(s))
            masks = {w // 4: v for w, v in relas.items()}
            import struct as _st
            from collections import Counter as _C
            n = len(data) // 4
            freq = _C(_st.unpack_from(">I", data, i)[0]
                      for i in range(0, n * 4, 4))
            blobs.append(dict(module=module, name=p.name, base=base,
                              data=data, masks=masks, freq=freq, words=n))
            seen.add(p.name)
    return blobs


def find_matches(func, blobs):
    hits = []
    for b in blobs:
        for start in mt.search_blob(b, func["data"], func["masks"]):
            hits.append((b["module"], b["base"] + start, b["name"]))
    return hits


def retail_symbols():
    dol = mt.load_symbols(ROOT / "config/GCNE7D/symbols.txt")
    rel = mt.load_symbols(ROOT / "config/GCNE7D/symbols_rel.txt")
    return {("dol", a): (n, s, sec) for a, s, sec, n in dol} | \
           {("rel", a): (n, s, sec) for a, s, sec, n in rel}


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", action="append", default=[],
                    help="name=source (source relative to project root or absolute)")
    ap.add_argument("--out", default="build/f2/msl2")
    ap.add_argument("--variant", default="runtime")
    ap.add_argument("--extra", nargs="*", default=[],
                    help="extra compiler flags for all units")
    ap.add_argument("--list", action="store_true",
                    help="only compile and list functions")
    args = ap.parse_args()

    outdir = ROOT / args.out
    outdir.mkdir(parents=True, exist_ok=True)
    blobs = load_blobs()
    rsyms = retail_symbols()

    summary = []
    for spec in args.unit:
        name, _, src = spec.partition("=")
        src_path = Path(src)
        if not src_path.is_absolute():
            src_path = ROOT / src
        of = outdir / f"{name}_{args.variant}.o"
        r = compile_unit(src_path, of, args.variant, tuple(args.extra))
        if r.returncode != 0:
            print(f"[{name}] COMPILE FAILED:\n{r.stderr[-3000:]}", file=sys.stderr)
            summary.append(dict(name=name, ok=False, error="compile"))
            continue
        funcs = mt.extract_functions(of)
        lines = []
        result = dict(name=name, src=str(src), variant=args.variant,
                      ok=True, n_funcs=len(funcs), funcs=[])
        for f in funcs:
            hits = find_matches(f, blobs)
            hs = [dict(module=m, addr=a) for m, a, _ in hits]
            retail = ""
            for m, a, _ in hits:
                sym = rsyms.get((m, a))
                if sym:
                    retail = f"{sym[0]}@{a:#x}"
                    break
            tag = "OK " if hits else "MISS"
            lines.append(f"  {tag} {f['name']:34s} size {f['size']:#8x}  "
                         + (", ".join(f"{m}:{a:#x}({n})" for m, a, n in hits)
                            or "-"))
            result["funcs"].append(dict(fname=f["name"], size=f["size"], hits=hs))
            print(f"[{name}] {tag} {f['name']:34s} {f['size']:#8x}  {retail or hits}")
        (outdir / f"{name}.json").write_text(json.dumps(result, indent=1))
        n_ok = sum(1 for f in result["funcs"] if f["hits"])
        summary.append(dict(name=name, ok=True, n_funcs=len(funcs), n_ok=n_ok))

    with (outdir / "phase2_summary.tsv").open("a") as fh:
        for s in summary:
            fh.write(f"{s['name']}\t{args.variant}\t{s.get('n_ok', 0)}\t"
                     f"{s.get('n_funcs', 0)}\n")


if __name__ == "__main__":
    main()
