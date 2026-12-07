#!/usr/bin/env python3
"""Filter the REL symbols file down to sections dtk can resolve pre-analysis.

dtk 1.9.1 names only `.text` and `.bss` when loading a REL (`process_rel`);
`.ctors`/`.dtors`/`.rodata`/`.data` get their names later, during analysis
(`FindRelCtorsDtors`/`FindRelRodataData`).  `apply_symbols_file` runs BEFORE
that, so a symbols file containing entries in those sections fails with
"Section .ctors not found" — and dtk's own write-back always adds them.

This script strips those entries from config/GCNE7D/symbols_rel.txt after each
`dtk dol split`, keeping the file loadable.  Run from the repo root.
"""

import re
import sys
from pathlib import Path

PATH = Path("config/GCNE7D/symbols_rel.txt")
KEEP = {".text", ".bss"}

line_re = re.compile(r"^\s*(\S+)\s*=\s*([A-Za-z0-9.]+):")


def scrub_dep(dep_path: Path) -> None:
    """Remove symbols_rel.txt from dtk's depfile.

    dtk rewrites the symbols file on every split (its write-back is not
    idempotent once the file is filtered), which would make the dep dirty on
    every build and loop the `split` rule forever. Symbol renames do not
    affect the linked bytes, so tracking the file as a dep is unnecessary.
    """
    if not dep_path.is_file():
        return
    needle = "config/GCNE7D/symbols_rel.txt"
    lines = dep_path.read_text(errors="replace").splitlines()
    out = [l for l in lines if needle not in l]
    if len(out) != len(lines):
        dep_path.write_text("\n".join(out) + "\n")


def main() -> int:
    if not PATH.is_file():
        return 0
    out = []
    dropped = 0
    for line in PATH.read_text().splitlines():
        m = line_re.match(line)
        if m and m.group(2) not in KEEP:
            dropped += 1
            continue
        out.append(line)
    PATH.write_text("\n".join(out) + "\n")
    print(f"filter_rel_symbols: dropped {dropped} entries outside {sorted(KEEP)}")
    for arg in sys.argv[1:]:
        scrub_dep(Path(arg))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
