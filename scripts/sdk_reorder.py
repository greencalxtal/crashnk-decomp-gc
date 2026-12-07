#!/usr/bin/env python3
"""Reorder the top-level function definitions of an SDK C file to retail order.

mwcc emits functions in source order, but our image's SDK drop was built from
sources whose function order differs from the public decomps.  A vendored unit
only reproduces a contiguous retail `.text` block when its functions appear in
retail order, so this tool rewrites the C file accordingly.

Parsing notes: the Dolphin SDK sources mix three definition styles
(`type f(args)\n{`, multi-line parameter lists, and one-liners
`type f(args) { ... }`).  The splitter therefore walks each unindented
declaration and looks for the first `{` before any `;`, then brace-matches to
the closing `}`.  Everything that is not a definition (includes, typedefs,
globals, prototypes, comments) is hoisted to the top in original order.

Usage:
  python3 scripts/sdk_reorder.py --src in.c --out out.c \
      --order A,B,C [--drop X,Y]
"""
import argparse
import re
import sys


def split_source(text):
    lines = text.split("\n")
    n = len(lines)
    blocks = []
    used = [False] * n

    def find_end(i, col):
        """Return the line index where the brace opened at (i, col) closes."""
        depth = 0
        j = i
        while j < n:
            line = lines[j]
            start = col if j == i else 0
            k = start
            while k < len(line):
                c = line[k]
                if c == "{":
                    depth += 1
                elif c == "}":
                    depth -= 1
                    if depth == 0:
                        return j
                k += 1
            j += 1
        return None

    i = 0
    while i < n:
        line = lines[i]
        if not line or line[0] in " \t#}":
            i += 1
            continue
        # accumulate an unindented declaration header
        j = i
        head = ""
        brace_pos = None
        while j < n:
            seg = lines[j]
            for k, c in enumerate(seg if j > i else seg):
                if c == ";":
                    brace_pos = None
                    break
                if c == "{":
                    brace_pos = (j, k)
                    break
            if brace_pos is not None:
                break
            if ";" in seg:
                break
            # a header cannot run past a blank line followed by a definition
            j += 1
            if j - i > 12:
                break
        if brace_pos is None:
            # plain declaration: skip to the line containing ';'
            while j < n and ";" not in lines[j]:
                j += 1
            i = j + 1
            continue
        end = find_end(brace_pos[0], brace_pos[1])
        if end is None:
            i += 1
            continue
        pre = " ".join(l.strip() for l in lines[i:brace_pos[0]] +
                       [lines[brace_pos[0]][:brace_pos[1]]])
        header = " ".join(l.strip() for l in lines[i:brace_pos[0] + 1])
        # only real function definitions: header ends with ')' and has no
        # initialiser / typedef / struct body
        if (not pre.rstrip().endswith(")") or "=" in pre
                or pre.lstrip().startswith("typedef")):
            i = end + 1
            continue
        m = re.search(r"([A-Za-z_]\w*)\s*\(", header)
        name = m.group(1) if m else header[:40]
        # attach directly preceding unindented comment lines
        s = i
        while s > 0 and (lines[s - 1].startswith("/*") or
                         lines[s - 1].startswith("//")):
            s -= 1
        blocks.append((s, end, name))
        for k in range(s, end + 1):
            used[k] = True
        i = end + 1
    return lines, blocks, used


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--src", required=True)
    ap.add_argument("--out", required=True)
    ap.add_argument("--order", required=True)
    ap.add_argument("--drop", default="")
    ap.add_argument("--keep-unknown", action="store_true")
    args = ap.parse_args()

    order = [x for x in args.order.split(",") if x]
    drop = {x for x in args.drop.split(",") if x}
    text = open(args.src).read()
    lines, blocks, used = split_source(text)
    n = len(lines)

    by_name = {}
    for s, e, name in blocks:
        by_name.setdefault(name, []).append((s, e))

    unknown = [b for b in blocks if b[2] not in order and b[2] not in drop]
    for b in unknown:
        sys.stderr.write(f"WARN: source function not in --order/--drop: {b[2]}\n")
    missing = [x for x in order if x not in by_name]
    for x in missing:
        sys.stderr.write(f"WARN: --order name not found in source: {x}\n")

    out = []
    prev_blank = False
    for k in range(n):
        if used[k]:
            continue
        ln = lines[k]
        blank = ln.strip() == ""
        if blank and prev_blank:
            continue
        out.append(ln)
        prev_blank = blank
    while out and out[-1].strip() == "":
        out.pop()

    written = set()
    for name in order:
        if name in drop or name not in by_name or name in written:
            continue
        for s, e in by_name[name]:
            out.append("")
            out.extend(lines[s:e + 1])
            written.add(name)
    if args.keep_unknown:
        for s, e, name in unknown:
            out.append("")
            out.extend(lines[s:e + 1])

    out.append("")
    open(args.out, "w").write("\n".join(out))
    print(f"{args.out}: {len(written)} written, {len(drop)} dropped, "
          f"{len(unknown)} unknown")
    return 0


if __name__ == "__main__":
    sys.exit(main())
