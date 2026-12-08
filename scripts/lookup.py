#!/usr/bin/env python3
"""Map an address or symbol to its split unit, carve and retail disassembly.

Usage:
    python3 scripts/lookup.py <addr|symbol>            # DOL
    python3 scripts/lookup.py --rel <addr|symbol>       # REL module

Examples:
    python3 scripts/lookup.py 0x8001C578
    python3 scripts/lookup.py --rel 0xA25C0
    python3 scripts/lookup.py igArenaMemoryPool_getMetaObject

Reads config/GCNE7D/symbols.txt (or symbols_rel.txt), splits.txt (or
splits_rel.txt), lists build/GCNE7D/obj/*.o (or main_rel/obj), and disassembles
the retail slice with the bundled binutils.
"""
import argparse
import re
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
BINUTILS = ROOT / "build/tools/binutils/powerpc-eabi-objdump"
DOL = ROOT / "orig/GCNE7D/sys/main.dol"
REL = ROOT / "orig/GCNE7D/sys/main.rel"
DOL_TEXT_FILE, DOL_TEXT_VA = 0x2640, 0x80005980
REL_TEXT_FILE = 0xFC


def parse_symbols(path):
    out = {}
    for line in path.read_text().splitlines():
        m = re.match(r"(\S+) = \.(\w+):0x([0-9A-Fa-f]+);.*?(?:// type:(\w+))?(?:.*?size:0x([0-9A-Fa-f]+))?", line)
        if m:
            out[m.group(1)] = (int(m.group(3), 16), m.group(2), int(m.group(5), 16) if m.group(5) else 0)
    return out


def parse_splits(path):
    units, cur = [], None
    if not path.exists():
        return units
    for line in path.read_text().splitlines():
        m = re.match(r"^(\S+):$", line)
        if m:
            cur = {"name": m.group(1), "carves": []}
            units.append(cur)
            continue
        m = re.match(r"\t\.(\w+)\s+start:(0x[0-9A-Fa-f]+) end:(0x[0-9A-Fa-f]+)", line)
        if m and cur is not None:
            cur["carves"].append((m.group(1), int(m.group(2), 16), int(m.group(3), 16)))
        elif line.strip() and not line.startswith("\t") and not line.startswith("#"):
            cur = None
    return units


def find_object(objdir, addr, symbols):
    """Best-effort: auto_<sec>_<start>_<kind>.o by range, else by symbol scan."""
    best = None
    for p in sorted(objdir.glob("*.o")):
        m = re.match(r"auto_\d+_([0-9A-Fa-f]+)_(\w+)\.o$", p.name)
        if m:
            start = int(m.group(1), 16)
            if start <= addr and (best is None or start > best[0]):
                best = (start, p.name)
    # named objects: match a symbol whose address is addr and lives in the object
    nm = subprocess.run([str(ROOT / "build/tools/binutils/powerpc-eabi-nm"), str(objdir / "x")],
                        capture_output=True) if False else None
    return best[1] if best else None


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("target")
    ap.add_argument("--rel", action="store_true")
    ap.add_argument("--disasm", type=int, default=0x20, help="bytes to disassemble")
    args = ap.parse_args()

    sym_path = ROOT / ("config/GCNE7D/symbols_rel.txt" if args.rel else "config/GCNE7D/symbols.txt")
    split_path = ROOT / ("config/GCNE7D/splits_rel.txt" if args.rel else "config/GCNE7D/splits.txt")
    symbols = parse_symbols(sym_path)

    if re.fullmatch(r"(0x)?[0-9A-Fa-f]+", args.target):
        addr = int(args.target, 16) if args.target.lower().startswith("0x") else int(args.target, 16)
        name = next((n for n, (a, s, sz) in symbols.items() if a == addr), None)
    else:
        name = args.target
        if name not in symbols:
            print(f"symbol {name!r} not found in {sym_path.relative_to(ROOT)}")
            return 1
        addr = symbols[name][0]
    print(f"{'REL' if args.rel else 'DOL'} target: {name or '(unnamed)'} @ {addr:#x}")

    for u in parse_splits(split_path):
        for sect, a, b in u["carves"]:
            if a <= addr < b:
                print(f"carve: {u['name']} .{sect}:{a:#x}..{b:#x}")

    objdir = ROOT / ("build/GCNE7D/main_rel/obj" if args.rel else "build/GCNE7D/obj")
    owner = find_object(objdir, addr, symbols)
    if owner:
        print(f"nearest auto object: {objdir.relative_to(ROOT)}/{owner}")

    img = REL if args.rel else DOL
    file_off = (REL_TEXT_FILE if args.rel else DOL_TEXT_FILE) + (addr - (0 if args.rel else DOL_TEXT_VA))
    data = img.read_bytes()[file_off:file_off + args.disasm]
    with tempfile.NamedTemporaryFile(suffix=".bin", delete=False) as f:
        f.write(data)
        tmp = f.name
    out = subprocess.run([str(BINUTILS), "-D", "-b", "binary", "-m", "powerpc", "-EB",
                          f"--adjust-vma={addr:#x}", tmp], capture_output=True, text=True).stdout
    print("\n".join(l for l in out.splitlines() if re.match(r"^\s*[0-9a-f]+:", l)))
    return 0


if __name__ == "__main__":
    sys.exit(main())
