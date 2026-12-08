#!/usr/bin/env python3
"""Validate a candidate unit and print its integration recipe (never applies).

Usage:
    python3 scripts/adopt_unit.py --unit rel/evt_handlers_a.cpp \
        --section .text --start 0xA25C0 --end 0xA33CC [--module rel]

What it does:
  1. Compares the built C object (build/GCNE7D/src/<unit>.o) against the dtk
     target object (build/GCNE7D/obj/<unit>.o or main_rel/obj), per section,
     word-masked where either side has a relocation (scripts/verify_units.py
     machinery). Prints MATCH / MISMATCH.
  2. If MATCH, prints the exact splits block, the configure.py Object() line
     with the right mw_version, and checks every symbol the unit defines
     against symbols.txt and symbols_rel.txt (cross-module collisions are a
     hard link error: a REL function must never share a name with a DOL
     symbol it imports).
"""
import argparse
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "scripts"))
from verify_units import Elf, compare  # noqa: E402

MW_VERSION = {"runtime": "GC/2.7", "sdk": "GC/1.2.5n", "rel": "GC/2.7"}


def symbol_names(path):
    return {m.group(1) for line in Path(path).read_text().splitlines()
            if (m := re.match(r"(\S+) = \.", line))}


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", required=True)
    ap.add_argument("--section", default=".text")
    ap.add_argument("--start", required=True)
    ap.add_argument("--end", required=True)
    ap.add_argument("--module", choices=["dol", "rel"], default=None)
    args = ap.parse_args()

    unit = args.unit
    is_rel = args.module == "rel" or unit.startswith("rel/")
    src = ROOT / "build/GCNE7D/src" / (unit.rsplit(".", 1)[0] + ".o")
    tgt = (ROOT / "build/GCNE7D/main_rel/obj" if is_rel else ROOT / "build/GCNE7D/obj") / (unit.rsplit(".", 1)[0] + ".o")
    print(f"unit {unit}\n  src {src.relative_to(ROOT)}\n  tgt {tgt.relative_to(ROOT)}")
    if not src.exists() or not tgt.exists():
        print("  MISSING object(s) - build the unit first")
        return 1

    bad = compare(Elf(src), Elf(tgt), [args.section])
    if bad:
        print("  MISMATCH: " + "; ".join(f"{s} {w}" for s, w in bad))
        return 1
    print(f"  MATCH {args.section} ({args.start}..{args.end})")

    kind = unit.split("/")[0]
    mw = MW_VERSION.get(kind, "GC/2.7")
    splits = "splits_rel.txt" if is_rel else "splits.txt"
    print(f"\n--- {splits} ---\n{unit}:\n\t{args.section:<10} start:0x{int(args.start, 16):08X} end:0x{int(args.end, 16):08X}")
    print(f"\n--- configure.py ---\n            Object(Matching, \"{unit}\"),  # mw_version {mw}")

    dol_names = symbol_names(ROOT / "config/GCNE7D/symbols.txt")
    rel_names = symbol_names(ROOT / "config/GCNE7D/symbols_rel.txt")
    other = dol_names if is_rel else rel_names
    own, other_file = (rel_names, "symbols.txt") if is_rel else (dol_names, "symbols_rel.txt")
    elf = Elf(src)
    defined = [s for s in elf.symtab_names() if s and s not in ("",)]
    collisions = sorted(set(defined) & other)
    print(f"\n--- symbol check ({len(defined)} defined) ---")
    if collisions:
        print(f"  COLLISIONS with {other_file} (must be renamed): {collisions}")
    else:
        print("  no cross-module collisions")
    return 0


if __name__ == "__main__":
    sys.exit(main())
