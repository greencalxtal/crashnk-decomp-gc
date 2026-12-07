#!/usr/bin/env python3
"""Coordinator-side verification of adopted MSL units.

For every unit carved in splits.txt under runtime/Runtime/ and runtime/MSL_C/,
take the object ninja built from our source (build/GCNE7D/src/...), extract its
functions and require every one of them to be found (full-function,
reloc-masked) somewhere in the retail split objects.

Prints a keep/drop verdict per unit and writes the keep list to
build/f2/msl_verified_units.json.

Usage: python3 scripts/msl_verify_units.py [--json PATH]
"""
import argparse
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "scripts"))
sys.path.insert(0, str(ROOT / "tools"))
import msl_phase2 as p2  # noqa: E402
import msl_transfer as mt  # noqa: E402


def carved_units():
    units, cur = [], None
    for line in (ROOT / "config/GCNE7D/splits.txt").read_text().splitlines():
        m = re.match(r"^(runtime/(?:Runtime|MSL_C)/\S+):$", line)
        if m:
            cur = {"name": m.group(1), "carves": []}
            units.append(cur)
            continue
        if cur is not None:
            m2 = re.match(r"\t\.(\w+)\s+start:(0x[0-9A-Fa-f]+) end:(0x[0-9A-Fa-f]+)", line)
            if m2:
                cur["carves"].append((m2.group(1), int(m2.group(2), 16), int(m2.group(3), 16)))
            elif line.strip() and not line.startswith("\t") and not line.startswith("#"):
                cur = None
    return units


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--json", type=Path, default=ROOT / "build/f2/msl_verified_units.json")
    args = ap.parse_args()

    blobs = p2.load_blobs()
    keep, drop = [], []
    for u in carved_units():
        obj = ROOT / "build/GCNE7D/src" / (u["name"].rsplit(".", 1)[0] + ".o")
        if not obj.exists():
            drop.append((u["name"], "no object"))
            continue
        elf = mt.Elf(obj.read_bytes())
        funcs = mt.extract_functions(obj)
        if not funcs:
            drop.append((u["name"], "no functions"))
            continue
        misses = []
        for f in funcs:
            if not p2.find_matches(f, blobs):
                misses.append(f["name"])
        text_carve = next((c for c in u["carves"] if c[0] == "text"), None)
        size = elf.sec(".text")["size"] if elf.sec(".text") else 0
        if text_carve and size != text_carve[2] - text_carve[1]:
            misses.append(f"text size {size:#x} != carve {text_carve[2]-text_carve[1]:#x}")
        if misses:
            drop.append((u["name"], ", ".join(misses[:4])))
        else:
            keep.append(u["name"])
        print(f"{'KEEP' if not misses else 'DROP'} {u['name']}" +
              (f"  [{'; '.join(misses[:3])}]" if misses else ""))
    print(f"\nkeep {len(keep)} / drop {len(drop)} (of {len(keep)+len(drop)})")
    args.json.parent.mkdir(parents=True, exist_ok=True)
    args.json.write_text(json.dumps({"keep": keep, "drop": [d[0] for d in drop]}, indent=1))


if __name__ == "__main__":
    main()
