#!/usr/bin/env python3
"""Find the retail .sdata/.sbss/.rodata/.data/.bss/.sdata2 slots for the
statics of vendored MSL units.

For every data symbol in a compiled unit object, search the retail split data
objects (word-aligned, reloc-masked) for a byte-identical match and report the
candidate retail address.  SDA21 references from matched code are the
authoritative check afterwards (see docs).
"""

import struct
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import msl_transfer as mt  # noqa: E402

ROOT = mt.ROOT

DATA_BLOBS = [
    ("dol", "build/GCNE7D/obj"),
    ("rel", "build/GCNE7D/main_rel/obj"),
]
DATA_SECTIONS = (".sdata", ".sbss", ".rodata", ".data", ".bss", ".sdata2",
                 ".sbss2", ".dtors", ".ctors")


def load_data_blobs():
    out = []
    for module, d in DATA_BLOBS:
        for p in sorted((ROOT / d).glob("auto_*.o")):
            elf = mt.Elf(p.read_bytes())
            for sec in elf.sections:
                if sec["sname"] in DATA_SECTIONS and sec["size"] > 0:
                    data = elf.sec_data(sec)
                    relas = elf.relas(elf.sections.index(sec))
                    masks = {w // 4: v for w, v in relas.items()}
                    base = None
                    m = mt.UNIT_RX.match(p.name)
                    if m and m.group(2) == sec["sname"][1:]:
                        base = int(m.group(1), 16)
                    out.append(dict(module=module, name=p.name, sec=sec["sname"],
                                    base=base, data=data, masks=masks,
                                    size=sec["size"]))
    return out


def find_slot(blobs, data, masks, size, sname):
    """yield (module, addr) of byte-identical (masked) matches."""
    hits = []
    n = size
    if n == 0:
        return hits
    for b in blobs:
        if b["sec"] != sname or len(b["data"]) < n:
            continue
        nb = n // 4
        nd = len(b["data"]) // 4
        for w0 in range(nd - nb + 1):
            ok = True
            for i in range(nb):
                m = masks.get(i * 4, 0xFFFFFFFF) & b["masks"].get(w0 + i, 0xFFFFFFFF)
                a = struct.unpack_from(">I", data, i * 4)[0] & m
                x = struct.unpack_from(">I", b["data"], (w0 + i) * 4)[0] & m
                if a != x:
                    ok = False
                    break
            if ok:
                addr = b["base"] + w0 * 4 if b["base"] is not None else None
                hits.append((b["module"], addr, b["name"], b["sec"]))
    return hits


def main():
    blobs = load_data_blobs()
    import msl_phase2 as mp
    args = sys.argv[1:]
    outdir = ROOT / "build/f2/msl2"
    for spec in args:
        name, _, src = spec.partition("=")
        exe = ROOT / "build/compilers/GC/2.7/mwcceppc.exe"
        flags = mp.VARIANTS["runtime"].split()
        for inc in mp.INC_DIRS:
            flags += ["-i", inc]
        of = outdir / f"{name}.o"
        of.parent.mkdir(parents=True, exist_ok=True)
        r = subprocess.run(["build/tools/wibo", str(exe), *flags, src,
                            "-o", str(of)], cwd=ROOT, capture_output=True)
        if r.returncode != 0:
            print(f"[{name}] compile failed")
            continue
        elf = mt.Elf(of.read_bytes())
        print(f"== unit {name} ({src})")
        for sec in elf.sections:
            if sec["sname"] in DATA_SECTIONS and sec["size"] > 0:
                data = elf.sec_data(sec)
                relas = elf.relas(elf.sections.index(sec))
                masks = {w: mk for w, mk in relas.items()}
                # align masks to word offsets
                print(f"  .{sec['sname'][1:]}: size {sec['size']:#x}")
                for sym in elf.symbols():
                    if sym["shndx"] != elf.sections.index(sec) or sym["size"] == 0:
                        continue
                    d = data[sym["value"]:sym["value"] + sym["size"]]
                    sm = {k - sym["value"]: v for k, v in masks.items()
                          if sym["value"] <= k < sym["value"] + sym["size"]}
                    hits = find_slot(blobs, d, sm, sym["size"], sec["sname"])
                    hits = [h for h in hits if h[1] is not None]
                    hs = ", ".join(f"{m}:{a:#x}" for m, a, _, _ in hits[:6])
                    print(f"    {sym['name']:34s} size {sym['size']:#6x} -> "
                          f"{hs or 'NO SLOT FOUND'}")


if __name__ == "__main__":
    main()
