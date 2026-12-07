#!/usr/bin/env python3
"""Merge candidate symbol files into config/GCNE7D/symbols.txt safely.

Usage:
    python3 tools/merge_symbols.py <candidates.txt> [--dry-run]

Candidate files use the dtk symbols.txt line format:
    name = .text:0xADDR; // type:function size:0xNN

Validation (fail-fast, inspired by the DOL/REL collision bug found 2026-12-07):
  1. Every candidate address must already exist in symbols.txt (rename only;
     never add/remove entries — the byte-exact link depends on the entry set).
  2. New name must not exist anywhere in symbols.txt.
  3. New name must not exist in symbols_rel.txt (cross-module link collision).
  4. Entry must remain function/object of the same section.
"""
import argparse
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
SYM = ROOT / "config/GCNE7D/symbols.txt"
SYM_REL = ROOT / "config/GCNE7D/symbols_rel.txt"

LINE_RE = re.compile(r"^(\S+) = \.(\w+):0x([0-9a-fA-F]+); // (.+)$")


def parse(path):
    entries = {}  # (section, addr) -> name
    names = set()
    for line in path.read_text().splitlines():
        m = LINE_RE.match(line)
        if m:
            entries[(m.group(2), m.group(3).upper())] = m.group(1)
            names.add(m.group(1))
    return entries, names


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("candidates", type=Path)
    ap.add_argument("--dry-run", action="store_true")
    args = ap.parse_args()

    sym_entries, sym_names = parse(SYM)
    rel_names = parse(SYM_REL)[1]

    cand = {}
    for line in args.candidates.read_text().splitlines():
        m = LINE_RE.match(line)
        if not m:
            if line.strip() and not line.lstrip().startswith("//"):
                print(f"SKIP (unparsed): {line}")
            continue
        cand[(m.group(2), m.group(3).upper())] = (m.group(1), line)

    print(f"candidates: {len(cand)}")
    errors, applied = [], 0
    lines = SYM.read_text().splitlines()
    out = []
    for line in lines:
        m = LINE_RE.match(line)
        if m:
            key = (m.group(2), m.group(3).upper())
            if key in cand:
                new_name, cand_line = cand[key]
                if new_name in sym_names:
                    errors.append(f"name already in symbols.txt: {new_name}")
                elif new_name in rel_names:
                    errors.append(f"cross-module collision with symbols_rel.txt: {new_name}")
                elif key in {k for k, v in cand.items() if v[0] != new_name}:
                    pass
                else:
                    out.append(cand_line)
                    applied += 1
                    continue
        out.append(line)

    for key, (name, _) in cand.items():
        if key not in sym_entries:
            errors.append(f"address not found in symbols.txt: {key}")

    print(f"apply: {applied} renames")
    if errors:
        print(f"ERRORS ({len(errors)}):")
        for e in errors:
            print(f"  - {e}")
        return 1
    if not args.dry_run:
        SYM.write_text("\n".join(out) + "\n")
        print(f"written: {SYM}")
    else:
        print("(dry run, nothing written)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
