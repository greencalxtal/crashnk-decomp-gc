#!/usr/bin/env python3
"""Rank decomp-permuter candidates by *retail word match*, not permuter score.

decomp-permuter optimises a diff-alignment score (insert/delete/reorder
penalties).  It happily reports "improvements" that do not increase the number
of matching instructions.  This script takes the `output-*/source.c` files the
permuter saved in a run directory, compiles each one with that directory's own
`compile.sh` (so compiler version and flags come from the setup), and scores
them against the retail bytes of the DOL region with the same relocation mask
that `scripts/mwcc_sweep.py` uses (SDA21/ADDR16/HA/LO -> 0xFFFF0000,
REL24 -> 0xFC000003).

Example:

    python3 tools/perm_rank.py --va 0x800D23C4 --size 0xA0 \
        --perm-dir /tmp/opencode/perm/fn_800D23C4b --top 10
"""

import argparse
import os
import re
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))

from perm_setup import extract  # noqa: E402

READELF = ROOT / "build/tools/binutils/powerpc-eabi-readelf"


def reloc_masks(obj):
    masks = {}
    info = subprocess.run([str(READELF), "-r", str(obj)],
                          capture_output=True, text=True).stdout
    for line in info.splitlines():
        m = re.match(r"([0-9a-f]{8})\s+[0-9a-f]+\s+(R_PPC_\S+)", line)
        if not m:
            continue
        off = int(m.group(1), 16) & ~3
        masks[off] = 0xFC000003 if m.group(2).endswith("REL24") else 0xFFFF0000
    return masks


def text_section(obj):
    info = subprocess.run([str(READELF), "-S", str(obj)],
                          capture_output=True, text=True).stdout
    m = re.search(r"\.text\s+PROGBITS\s+[0-9a-f]+\s+([0-9a-f]+)\s+([0-9a-f]+)",
                  info)
    if not m:
        return b""
    data = Path(obj).read_bytes()
    off, size = int(m.group(1), 16), int(m.group(2), 16)
    return data[off:off + size]


def score(code, target, masks):
    words = 0
    for i in range(0, min(len(code), len(target)), 4):
        mask = masks.get(i, 0xFFFFFFFF)
        a = int.from_bytes(code[i:i + 4], "big")
        b = int.from_bytes(target[i:i + 4], "big")
        if (a ^ b) & mask == 0:
            words += 1
    return words


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--va", required=True, type=lambda s: int(s, 0))
    ap.add_argument("--size", required=True, type=lambda s: int(s, 0))
    ap.add_argument("--perm-dir", required=True)
    ap.add_argument("--dol", default=str(ROOT / "orig/GCNE7D/sys/main.dol"))
    ap.add_argument("--rel", action="store_true",
                    help="target is in the REL (main.rel); --va is a REL "
                         ".text offset (file offset 0xFC + va)")
    ap.add_argument("--top", type=int, default=10)
    args = ap.parse_args()

    if args.rel:
        rel = Path(ROOT / "orig/GCNE7D/sys/main.rel").read_bytes()
        target = rel[0xFC + args.va:0xFC + args.va + args.size]
    else:
        dol = Path(args.dol).read_bytes()
        _, target = extract(dol, args.va, args.size)
    total = len(target) // 4

    perm_dir = Path(args.perm_dir)
    compile_sh = perm_dir / "compile.sh"
    if not compile_sh.is_file():
        raise SystemExit(f"{compile_sh} not found (run tools/perm_setup.py)")

    cands = sorted(perm_dir.glob("output-*/source.c"),
                   key=lambda p: int(p.parent.name.split("-")[1]))
    if not cands:
        raise SystemExit(f"no output-*/source.c in {perm_dir}")
    print(f"{len(cands)} candidate(s) in {perm_dir} ({total} retail words)")

    results = []
    with tempfile.TemporaryDirectory() as tmp:
        obj = str(Path(tmp) / "cand.o")
        for cand in cands:
            r = subprocess.run([str(compile_sh), str(cand), "-o", obj],
                               capture_output=True)
            if r.returncode != 0:
                continue
            code = text_section(obj)
            results.append((score(code, target, reloc_masks(obj)),
                            len(code), cand.parent.name))
    if not results:
        raise SystemExit("no candidate compiled")

    base_words = None
    base = perm_dir / "base.c"
    if base.is_file():
        with tempfile.TemporaryDirectory() as tmp:
            obj = str(Path(tmp) / "base.o")
            if subprocess.run([str(compile_sh), str(base), "-o", obj],
                              capture_output=True).returncode == 0:
                base_words = score(text_section(obj), target, reloc_masks(obj))
    if base_words is not None:
        print(f"base.c: {base_words}/{total}")

    results.sort(key=lambda t: (t[1] == len(target), t[0]), reverse=True)
    print(f"{'words':>8}  {'size':>6}  candidate")
    seen = set()
    shown = 0
    for words, size, name in results:
        best_for_words = (words, size == len(target)) not in seen
        seen.add((words, size == len(target)))
        if not best_for_words:
            continue
        tag = "" if size == len(target) else "  (wrong size)"
        print(f"{words:>4}/{total:<3}  {size:#6x}  {name}{tag}")
        shown += 1
        if shown >= args.top:
            break
    return 0


if __name__ == "__main__":
    sys.exit(main())
