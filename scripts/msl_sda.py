#!/usr/bin/env python3
"""Resolve SDA (r13/r2) references inside retail DOL address ranges.

addr = (r13 | r2) + disp - 0x10000, r13 = .sdata+0x8000, r2 = .sdata2+0x8000
(DOL).  Prints every referenced address with the named symbol (if any) and the
referencing instruction addresses.
"""
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import msl_transfer as mt  # noqa: E402

ROOT = mt.ROOT
R13 = 0x80297280 + 0x8000
R2 = 0x80297A20 + 0x8000
LOAD_OPS = set(range(32, 56))  # lwz..stfdu family


def main():
    elf = mt.Elf((ROOT / "build/GCNE7D/main.elf").read_bytes())

    def rd(addr, n):
        for s in elf.sections:
            if s["type"] == 8 or not s["addr"]:
                continue
            if s["addr"] <= addr < s["addr"] + s["size"]:
                return elf.sec_data(s)[addr - s["addr"]:addr - s["addr"] + n]

    syms = {}
    for a, size, sec, n in mt.load_symbols(ROOT / "config/GCNE7D/symbols.txt"):
        syms[a] = n
    # section table for attribution
    secs = [(s["addr"], s["addr"] + s["size"], s["sname"])
            for s in elf.sections if s["addr"] and s["type"] != 8
            and s["sname"].startswith(".")]

    def sec_of(a):
        for lo, hi, name in secs:
            if lo <= a < hi:
                return name
        return "?"

    for spec in sys.argv[1:]:
        name, _, rng = spec.partition("=")
        lo, hi = (int(x, 16) for x in rng.split(":"))
        b = rd(lo, hi - lo)
        refs = {}
        for i in range(0, len(b), 4):
            w = struct.unpack_from(">I", b, i)[0]
            ra = (w >> 16) & 0x1F
            op = w >> 26
            if ra not in (13, 2) or op not in LOAD_OPS:
                continue
            disp = w & 0xFFFF
            base = R13 if ra == 13 else R2
            addr = base + disp - 0x10000
            refs.setdefault(addr, []).append(lo + i)
        print(f"== {name} {lo:#x}-{hi:#x}")
        for addr in sorted(refs):
            nm = syms.get(addr, "")
            print(f"  {sec_of(addr):9s} {addr:#x} x{len(refs[addr])} {nm}"
                  f"   @ {', '.join(f'{x:#x}' for x in refs[addr][:4])}")


if __name__ == "__main__":
    main()
