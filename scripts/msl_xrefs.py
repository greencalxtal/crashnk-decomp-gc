#!/usr/bin/env python3
"""Dump every relocation target of retail .text ranges (unit attribution).

For each range, prints the target symbols used by its functions (functions it
calls, data it references) — the inputs for splits.txt carves and symbol
naming.
"""
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import msl_transfer as mt  # noqa: E402

ROOT = mt.ROOT
RX = __import__("re").compile(r"auto_.*?_([0-9A-Fa-f]+)_(\w+)\.o$")


def load_named_syms(path):
    out = {}
    for a, s, sec, n in mt.load_symbols(path):
        out[n] = (a, s, sec)
    return out


def main():
    dol_syms = mt.load_symbols(ROOT / "config/GCNE7D/symbols.txt")
    rel_syms = mt.load_symbols(ROOT / "config/GCNE7D/symbols_rel.txt")
    addr2name = {}
    for a, s, sec, n in dol_syms:
        addr2name.setdefault(("dol", a), n)
    for a, s, sec, n in rel_syms:
        addr2name.setdefault(("rel", a), n)

    ranges = []
    for spec in sys.argv[1:]:
        name, _, rng = spec.partition("=")
        lo, hi = (int(x, 16) for x in rng.split(":"))
        ranges.append((name, lo, hi))

    for name, lo, hi in ranges:
        print(f"== {name} {lo:#x}-{hi:#x}")
        seen = set()
        for module, d in (("dol", "build/GCNE7D/obj"),
                          ("rel", "build/GCNE7D/main_rel/obj")):
            for p in sorted((ROOT / d).glob("auto_*.o")):
                m = RX.match(p.name)
                if not m:
                    continue
                base = int(m.group(1), 16)
                if not (base <= lo < base + 0x400000):
                    continue
                elf = mt.Elf(p.read_bytes())
                s = elf.sec(".text")
                if s is None or not (base <= lo < base + s["size"]):
                    continue
                syms = list(elf.symbols())
                for sec2 in elf.sections:
                    if sec2["type"] != 4 or sec2["info"] != elf.sections.index(s):
                        continue
                    dd = elf.sec_data(sec2)
                    for i in range(0, len(dd), 12):
                        ro, ri, ra = struct.unpack_from(">IIi", dd, i)
                        a = base + ro
                        if not (lo <= a < hi):
                            continue
                        si = (ri >> 8) & 0xFFFFFF
                        tn = syms[si]["name"] if si < len(syms) else "?"
                        key = (module, tn)
                        if key in seen:
                            continue
                        seen.add(key)
                        ta = addr2name.get((module, tn), ("?", "", ""))[0]
                        print(f"   {module} {ri&0xFF:3d} {a:#x} -> {tn}"
                              + (f" ({ta:#x})" if ta != "?" else ""))


if __name__ == "__main__":
    main()
