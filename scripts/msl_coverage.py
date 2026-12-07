#!/usr/bin/env python3
"""Coverage + next-unit analysis for the MSL transfer.

- Reads build/f2/msl/exact.tsv (mkdd) + build/f2/msl_melee/melee_exact.tsv and
  merges them into one matched set.
- Computes verified-transferable bytes vs total DOL+REL code.
- Finds MSL clusters in the DOL (contiguous runs of matched MSL functions) and
  lists the unnamed (fn_*) retail functions inside them, smallest first:
  the next-unit candidates.
"""

import csv
import json
import re
import sys
from bisect import bisect_right
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent

SYMBOL_RX = re.compile(
    r"^(\S+)\s*=\s*\.(\w+):0x([0-9A-Fa-f]+);.*?type:function size:0x([0-9A-Fa-f]+)")
PLACEHOLDER_RX = re.compile(r"^fn_[0-9A-Fa-f]+$")


def load_symbols(path):
    out = []
    for line in path.read_text().splitlines():
        m = SYMBOL_RX.match(line)
        if m:
            out.append((int(m.group(3), 16), int(m.group(4), 16),
                        "." + m.group(2), m.group(1)))
    return out


def load_exact(path):
    out = {}
    with open(path) as fh:
        rd = csv.DictReader(fh, delimiter="\t")
        for row in rd:
            out[(row["module"], int(row["addr"], 16))] = (
                row["name"], int(row["size"], 16), row["source_file"])
    return out


def main():
    exact = load_exact(ROOT / "build/f2/msl/exact_exact.tsv")
    melee = load_exact(ROOT / "build/f2/msl_melee/melee_exact.tsv")
    melee_only = {}
    for k, v in melee.items():
        if k not in exact:
            melee_only[k] = v
    exact.update(melee_only)

    dol_syms = load_symbols(ROOT / "config/GCNE7D/symbols.txt")
    rel_syms = load_symbols(ROOT / "config/GCNE7D/symbols_rel.txt")

    DOL_CODE = (0x2540 + 0x1E07A0)
    REL_CODE = 0x2F3170
    total = DOL_CODE + REL_CODE
    dol_matched = sum(s for (m, a), (_, s, _) in exact.items() if m == "dol")
    rel_matched = sum(s for (m, a), (_, s, _) in exact.items() if m == "rel")

    print(f"DOL code: {DOL_CODE:#x} B; REL .text: {REL_CODE:#x} B; "
          f"total {total:#x} B")
    print(f"verified byte-identical: DOL {dol_matched} B ({dol_matched/DOL_CODE:.2%}), "
          f"REL {rel_matched} B ({rel_matched/REL_CODE:.3%}), "
          f"total {dol_matched+rel_matched} B "
          f"({(dol_matched+rel_matched)/total:.2%})")
    print(f"functions: {sum(1 for _ in exact)} "
          f"(melee-only additions: {len(melee_only)})")

    # clusters in the DOL .text/.init: merge matched functions that are
    # < 0x1000 apart into one cluster
    dol_pts = sorted((a, s, n, src) for (m, a), (n, s, src) in exact.items()
                     if m == "dol")
    clusters = []
    for a, s, n, src in dol_pts:
        if clusters and a - (clusters[-1][1]) <= 0x1000:
            clusters[-1][1] = max(clusters[-1][1], a + s)
            clusters[-1][2].add(src)
        else:
            clusters.append([a, a + s, {src}])

    # unnamed functions inside clusters
    starts = sorted((a, size, name) for a, size, sec, name in dol_syms)
    inner = []
    matched_addrs = {a for (m, a), _ in exact.items()}
    for ca, cb, srcs in clusters:
        i = bisect_right(starts, (ca, 1 << 30, ""))
        while i < len(starts) and starts[i][0] < cb:
            a, size, name = starts[i]
            if a >= ca and PLACEHOLDER_RX.match(name) and a not in matched_addrs:
                inner.append((size, a, name, sorted(srcs)))
            i += 1
    inner.sort()
    with (ROOT / "build/f2/msl/next_candidates.tsv").open("w") as fh:
        fh.write("size\taddr\tretail_symbol\tcluster_sources\n")
        for size, a, name, srcs in inner:
            fh.write(f"{size:#x}\t{a:#x}\t{name}\t{','.join(srcs)}\n")

    print("\nMSL clusters in the DOL:")
    for ca, cb, srcs in clusters:
        print(f"  {ca:#x}-{cb:#x} ({cb-ca:#x} B) <- {', '.join(sorted(srcs))}")
    print(f"\nunnamed functions inside clusters: {len(inner)}; "
          f"10 smallest next-unit candidates:")
    for size, a, name, srcs in inner[:10]:
        print(f"  {a:#x}  size {size:#x}  {name}")

    out = dict(total_code=total, dol_code=DOL_CODE, rel_code=REL_CODE,
               matched_dol=dol_matched, matched_rel=rel_matched,
               matched_total=dol_matched + rel_matched,
               clusters=[[ca, cb, sorted(srcs)] for ca, cb, srcs in clusters],
               inner_count=len(inner))
    (ROOT / "build/f2/msl/coverage_summary.json").write_text(json.dumps(out, indent=1))


if __name__ == "__main__":
    main()
