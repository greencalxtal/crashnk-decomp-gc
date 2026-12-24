#!/usr/bin/env python3
"""Carve all of the REL's .text into translation units.

    python3 tools/carve_rel.py            # rewrite the auto/ units
    python3 tools/carve_rel.py --unit tu_240001c   # evidence for one unit

Run `ninja` first: the input is dtk's disassembly of the REL.

Evidence for the cuts (docs/GAME_FIRST_UNITS.md section 8):

- every .ctors word names a TU's static initializer, which follows the TU's
  own functions, and .ctors is in the same order as .text;
- template instantiations can follow the initializer. They are moved back
  only when they share a TU-local .rodata object with the unit before, plus
  the functions tied to them through the same data tables.

Hand-written entries of splits_rel.txt are kept as they are; every
`auto/tu_<address>.cpp` entry is regenerated around them. After adding an
entry that overlaps an auto unit, run this script again. An auto unit may hold
several original TUs (the ones without an initializer), and a hand-written one
only part of a TU.
"""

import argparse
import bisect
import collections
import json
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
BUILD = ROOT / "build/GCNE7D"
SPLITS = ROOT / "config/GCNE7D/splits_rel.txt"
AUTO = "auto/tu_"


class Item:
    def __init__(self, name, section, address, size):
        self.name, self.section = name, section
        self.address, self.size = address, size
        self.refs = []

    @property
    def end(self):
        return self.address + self.size


def load_rel(build=BUILD):
    """Functions, data objects and .ctors words of the REL, from dtk's asm."""
    config = json.loads((build / "config.json").read_text())
    module = next(m for m in config["modules"] if m["name"] == "main_rel")
    functions, objects, ctors = {}, {}, []
    for unit in module["units"]:
        stem = re.sub(r"\.(c|cpp|cp)$", "", unit["name"])
        section = current = None
        header = ctor_at = 0
        for line in (build / "main_rel/asm" / f"{stem}.s").read_text().splitlines():
            if m := re.match(r"# 0x([0-9A-F]+)\.\.0x[0-9A-F]+ \| size", line):
                header = int(m[1], 16)
            elif m := re.match(r"# \.\w+:0x[0-9A-F]+ \| 0x([0-9A-F]+) \| size: 0x([0-9A-F]+)", line):
                address, size = int(m[1], 16), int(m[2], 16)
            elif m := re.match(r"(?:\.section )?\.(text|ctors|dtors|rodata|data|bss)\b", line):
                section, ctor_at = "." + m[1], header
            elif m := re.match(r"\.(fn|obj) (\S+?),", line):
                current = Item(m[2], section, address, size)
                (functions if m[1] == "fn" else objects)[m[2]] = current
            elif line.startswith((".endfn", ".endobj")):
                current = None
            else:
                if section == ".ctors" and (m := re.match(r"\s*\.4byte (\S+)", line)):
                    ctors.append((ctor_at, m[1]))
                    ctor_at += 4
                if current and not line.startswith("#"):
                    body = re.sub(r"^/\*.*?\*/", "", line)
                    current.refs += re.findall(r"\b(?:fn|lbl|jumptable)_[\w$]+", body)
    return functions, objects, sorted(ctors)


def tu_boundaries(functions, objects, ctors):
    """Start address of every TU after the first."""
    order = sorted(functions.values(), key=lambda f: f.address)
    starts = [f.address for f in order]
    cuts = [functions[name].end for _, name in ctors]
    if cuts != sorted(cuts):
        raise SystemExit(".ctors order does not follow .text order")

    users = collections.defaultdict(list)      # rodata object -> functions
    tables = collections.defaultdict(set)      # function -> data tables
    for f in order:
        for ref in f.refs:
            if ref in objects and objects[ref].section == ".rodata":
                users[ref].append(f)
    for o in objects.values():
        if o.section == ".data":
            for ref in o.refs:
                if ref in functions:
                    tables[ref].add(o.name)

    for i, cut in enumerate(cuts):
        low = cuts[i - 1] if i else 0
        high = cuts[i + 1] if i + 1 < len(cuts) else order[-1].end
        shared = [
            f for fs in users.values()
            if any(low <= f.address < cut for f in fs)
            for f in fs if cut <= f.address < high
            # only constants used by exactly these two neighbours
            if all(low <= g.address < high for g in fs)
        ]
        at = bisect.bisect_left(starts, cut)
        if not any(f is order[at] for f in shared if at < len(order)):
            continue
        linked = set()
        while at < len(order) and order[at].address < high:
            f = order[at]
            mine = tables[f.name] | {r for r in f.refs if r in objects
                                     and objects[r].section == ".data"
                                     and f.name in objects[r].refs}
            if not (f in shared or mine & linked):
                break
            linked |= mine
            at += 1
        cuts[i] = order[at].address if at < len(order) else order[-1].end
    return cuts, order


def parse_splits(path=SPLITS):
    """(header, hand-written units, old auto units), each unit being
    {section: (start, end)} or, with attributes, (start, end, "align:4")."""
    header, *blocks = re.split(r"\n\n+", path.read_text().strip())
    units, old = {}, {}
    for block in blocks:
        name, *lines = block.splitlines()
        name = name.rstrip(":")
        # an auto unit with a source file is hand-owned: its range must not be re-carved
        auto = name.startswith(AUTO) and not (ROOT / "src/rel" / name).exists()
        sections = (old if auto else units)[name] = {}
        for line in lines:
            if not (m := re.match(r"\s+(\S+)\s+start:(0x\w+) end:(0x\w+)\s*(.*)", line)):
                continue
            start, end, attrs = int(m[2], 16), int(m[3], 16), [m[4]] if m[4] else []
            if m[1] in sections:  # a section may be listed in touching pieces
                first, last, *attrs = sections[m[1]]
                if last != start:
                    raise SystemExit(f"{name}: {m[1]} has a gap at {last:#x}")
                start = first
            sections[m[1]] = (start, end, *attrs)
    return header, units, old


def carve(order, cuts, ctors, functions, manual, old):
    """New auto units: every .text range no hand-written unit covers."""
    end = order[-1].end
    taken = sorted(u[".text"] for u in manual.values() if ".text" in u)
    edges = sorted({0, end, *cuts, *(x for r in taken for x in r)})
    owned_ctors = {a for u in manual.values() if ".ctors" in u
                   for a in range(*u[".ctors"], 4)}
    units = {}
    for start, stop in zip(edges, edges[1:]):
        if any(a <= start < b for a, b in taken):
            continue
        sections = {".text": (start, stop)}
        words = [a for a, name in ctors
                 if start <= functions[name].address < stop and a not in owned_ctors]
        if words:
            if words[-1] - words[0] != 4 * (len(words) - 1):
                raise SystemExit(f".ctors words of {start:#x} are not contiguous")
            sections[".ctors"] = (words[0], words[-1] + 4)
        name = f"{AUTO}{start:06x}.cpp"
        # dtk adds .dtors (and the like) to a unit itself: keep what it wrote.
        before = old.get(name, {})
        if before.get(".text") == sections[".text"]:
            sections = {**before, **sections}
        units[name] = sections
    return units


def write_splits(header, units, path=SPLITS):
    blocks = [header]
    for name, sections in sorted(units.items(),
                                 key=lambda u: u[1].get(".text", (-1, -1))):
        lines = [f"{name}:"]
        lines += [" ".join([f"\t{s:<11} start:0x{a:08X} end:0x{b:08X}", *attrs])
                  for s, (a, b, *attrs) in sections.items()]
        blocks.append("\n".join(lines))
    path.write_text("\n\n".join(blocks) + "\n")


def describe(name, units, order, objects):
    """Print the data a unit's functions use: what to carve when adopting it."""
    found = [u for u in units if name in u]
    if len(found) != 1:
        raise SystemExit(f"{len(found)} units match {name!r}")
    start, stop = units[found[0]][".text"]
    inside = [f for f in order if start <= f.address < stop]
    mine = {r for f in inside for r in f.refs if r in objects}
    shared = {r for f in order if not start <= f.address < stop
              for r in f.refs if r in mine}
    print(f"{found[0]}: .text {start:#x}..{stop:#x}, {len(inside)} functions, "
          f"{stop - start} bytes")
    for section in (".rodata", ".data", ".bss"):
        own = sorted((objects[r] for r in mine - shared
                      if objects[r].section == section), key=lambda o: o.address)
        if own:
            print(f"  {section:<8} used only here: {len(own)} objects in "
                  f"{own[0].address:#x}..{own[-1].end:#x}")
        others = [r for r in shared if objects[r].section == section]
        if others:
            print(f"  {section:<8} shared with other units: {len(others)} objects")


def main():
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--unit", help="show one unit's data instead of carving")
    args = ap.parse_args()

    functions, objects, ctors = load_rel()
    cuts, order = tu_boundaries(functions, objects, ctors)
    header, manual, old = parse_splits()
    auto = carve(order, cuts, ctors, functions, manual, old)
    units = {**manual, **auto}

    covered = sorted(u[".text"] for u in units.values() if ".text" in u)
    if covered[0][0] != 0 or covered[-1][1] != order[-1].end or any(
            a[1] != b[0] for a, b in zip(covered, covered[1:])):
        raise SystemExit("units overlap or leave .text uncovered")

    if args.unit:
        describe(args.unit, units, order, objects)
        return
    write_splits(header, units)
    print(f"{len(manual)} hand-written + {len(auto)} auto units cover "
          f"{order[-1].end} bytes of .text ({len(order)} functions, "
          f"{len(ctors)} initializers)")


if __name__ == "__main__":
    main()
