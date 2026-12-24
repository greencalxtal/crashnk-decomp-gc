#!/usr/bin/env python3
"""The mechanical half of a decomp job, on the worktree this file is in.

    unit.py add <dir> <start> <end>   # carve the unit, register it, stub the source
    unit.py done <unit> [--reason fn=text ...] [--trailer "Key: value"]
    unit.py check                     # both final builds, then back to matching

`add rel 0x1234 0x1300` is `rel/rel_1234.cpp`; any other <dir> is a DOL folder
(`add cri 0x801A5BD8 0x801A5C8C` is `cri/cri_801a5bd8.cpp`); `add auto 0x1a0b04
0x1a0c00` is the carved REL unit `auto/tu_1a0b04.cpp` in src/rel/auto/.  `done` builds,
reads report.json, promotes a unit that matches to `Object(Matching, ...)`,
otherwise keeps it `Equivalent` and writes one docs/EQUIVALENT.md row per
non-matching function (each needs a `--reason`), audits it and commits.  A unit
whose object lacks one of its functions is refused.
"""
import argparse
import json
import re
import subprocess
import sys
from pathlib import Path

import automerge

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import audit_equiv

ROOT = Path(__file__).resolve().parents[2]
CONFIGURE = ROOT / "configure.py"
EQUIVALENT = ROOT / "docs/EQUIVALENT.md"
REPORT = ROOT / "build/GCNE7D/report.json"


def carve(text, unit, start, end):
    """splits_rel.txt with [start, end) taken out of its auto/ block."""
    header, units = automerge.parse_splits(text)
    if unit in units:
        if unit.startswith("auto/"):
            if (".text", start, end) in automerge.ranges(units[unit]):
                return text
        else:
            sys.exit(f"{unit} is already in the splits file")
    for name, lines in units.items():
        spans = automerge.ranges(lines)
        if not (name.startswith("auto/") and any(s == ".text" and a <= start and end <= z for s, a, z in spans)):
            continue
        a, z = next((a, z) for s, a, z in spans if s == ".text")
        whole = (a, z) == (start, end)
        if len(spans) > 1 and not whole:
            sys.exit(f"{name} has data sections: split it by hand")
        del units[name]
        units[unit] = lines if whole else automerge.auto_block(start, end)[1]
        for lo, hi in ((a, start), (end, z)):
            if lo < hi:
                units.update([automerge.auto_block(lo, hi)])
        return automerge.format_splits(header, units)
    for name, lines in units.items():
        for sec, a, z in automerge.ranges(lines):
            if sec == ".text" and a < end and start < z:
                sys.exit(f"0x{start:X}-0x{end:X} overlaps {name}'s .text (0x{a:X}-0x{z:X}): not an auto/ range")
    sys.exit(f"0x{start:X}-0x{end:X} is free but has no auto/ block: pass a folder name instead")


def insert(text, unit, start, end):
    """splits.txt (no auto/ units) with a new block at its .text position."""
    blocks = text.rstrip("\n").split("\n\n")
    at = len(blocks)
    for i, block in enumerate(blocks):
        if block.startswith(unit + ":"):
            sys.exit(f"{unit} is already in the splits file")
        for sec, a, z in automerge.ranges(block.split("\n")):
            if sec != ".text":
                continue
            if a < end and start < z:
                sys.exit(f"0x{start:X}-0x{end:X} overlaps {block.split(':')[0]}")
            if a >= end:
                at = min(at, i)
    blocks.insert(at, f"{unit}:\n\t.text       start:0x{start:08X} end:0x{end:08X}")
    return "\n\n".join(blocks) + "\n"


def register(text, unit):
    """configure.py with `unit` next to the last one of its folder; auto/ ones live in src/rel."""
    if f'"{unit}"' in text:
        return text
    lines = text.split("\n")
    entry = re.compile(rf'^(\s*)(?:Object\(\w+, |Equivalent\()"{unit.split("/")[0]}/.*\),\s*$')
    last = max((i for i, l in enumerate(lines) if entry.match(l)), default=None)
    if last is None:
        sys.exit(f"no unit of {unit.split('/')[0]}/ in configure.py: register {unit} by hand")
    src_dir = ', src_dir="src/rel"' if unit.startswith("auto/") else ""
    lines.insert(last + 1, f'{entry.match(lines[last])[1]}Equivalent("{unit}"{src_dir}),')
    return "\n".join(lines)


def set_matching(text, unit, matching):
    """Switch the configure.py entry of `unit`, keeping its options."""
    new = "Object(Matching, " if matching else "Equivalent("
    return re.sub(rf'(?:Object\(\w+, |Equivalent\()(?="{re.escape(unit)}")', new, text)


def unit_name(path):
    """The configure.py name of a unit: auto/ ones may be given as their path, src/rel/auto/."""
    name = path.removeprefix("src/")
    return name.removeprefix("rel/") if name.startswith("rel/auto/") else name


def source_of(text, unit):
    """Source path of `unit` as report.json has it: configure.py may set its src_dir."""
    m = re.search(rf'"{re.escape(unit)}", src_dir="([^"]*)"', text)
    return f"{m[1] if m else 'src'}/{unit}"


def rows(text, unit, funcs, reasons):
    """EQUIVALENT.md with one up-to-date row per non-matching function of `unit`."""
    for name, size, pct in funcs:
        head = f"| `{unit}` | `{name}` |"
        old = re.compile(rf"^{re.escape(head)}.*\n", re.M)
        row = f"{head} {size} | {pct:.1f} | {reasons[name]} |\n" if pct < 100 else ""
        if old.search(text):
            text = old.sub(lambda m: row, text, count=1)
        else:
            text = text.rstrip("\n") + "\n" + row
    return text


def run(cmd, tail=30):
    p = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True)
    if p.returncode:
        print("\n".join((p.stdout + p.stderr).splitlines()[-tail:]))
    return p.returncode == 0


def build(*flags):
    return run([sys.executable, "configure.py", *flags]) and run(["ninja", "-j4"])


def measure(source):
    """([(function, bytes, fuzzy %)], data %) of the unit compiled from `source`."""
    for u in json.loads(REPORT.read_text())["units"]:
        if u["metadata"].get("source_path") == source:
            funcs = [(f["name"], int(f["size"]), float(f.get("fuzzy_match_percent", 0)))
                     for f in u.get("functions", [])]
            return funcs, float(u["measures"].get("matched_data_percent", 100))
    sys.exit(f"{source} is not in report.json: is it in splits and configure.py?")


def not_in_object(funcs, symbols):
    """Retail names of `funcs` that an object defining `symbols` does not provide.

    A `Class::method` may be there mangled; a free function may not: mangled
    means it lost its extern "C".  objdiff pairing a name that has no mangled
    twin (score above 0) is a static or __sinit_ the compiler named itself."""
    absent = []
    for name, _, pct in funcs:
        if name in symbols or ("::" in name and audit_equiv.find_function(symbols, name) is not None):
            continue
        if pct == 0 or any(s.startswith(name + "__") for s in symbols):
            absent.append(name)
    return absent


def add(args):
    start, end = int(args.start, 16), int(args.end, 16)
    prefix = args.dir
    unit = f"{args.dir}/{prefix}_{start:x}.cpp"
    if args.dir == "auto":
        unit = automerge.auto_block(start, end)[0]
    rel = args.dir in ("rel", "auto")
    splits = ROOT / "config/GCNE7D" / ("splits_rel.txt" if rel else "splits.txt")
    new_splits = (carve if rel else insert)(splits.read_text(), unit, start, end)
    before = CONFIGURE.read_text()
    if args.dir == "auto" and f'"{unit}"' in before and new_splits != splits.read_text():
        sys.exit(f"{unit} is already registered with another range")
    configure = register(before, unit)
    splits.write_text(new_splits)
    CONFIGURE.write_text(configure)
    source = ROOT / source_of(configure, unit)
    if not source.exists():
        source.parent.mkdir(parents=True, exist_ok=True)
        source.write_text(f"// {'main_rel' if rel else args.dir} unit .text 0x{start:X}-0x{end:X}\n")
    # configure.py alone reads a stale build/GCNE7D/config.json (dtk split output, REL units
    # missing); the objdiff.json target re-runs the split first, then configure.py.
    if not run(["ninja", "-j3", "objdiff.json"]):
        sys.exit("ninja objdiff.json failed after add: objdiff.json is stale")
    print(f"{source.relative_to(ROOT)} (splits, configure.py). Add its data ranges to {splits.name} if it owns any.")


def commit_paths(source):
    """This unit's source plus the shared files; other units' sources under src/ stay unstaged."""
    shared = ["include", "config", "configure.py", "docs/EQUIVALENT.md", "src/rel/twins", "src/ig/twins"]
    return [source, *(p for p in shared if (ROOT / p).exists())]


def registered(text):
    """Units that have a configure.py entry."""
    return set(re.findall(r'^[ \t]*(?:Object\(\w+, |Equivalent\()"([^"]+)"', text, re.M))


def own_splits(head, work, unit, rel):
    """The committed splits file `head` with only what `work` has for `unit`."""
    block = re.compile(rf"^{re.escape(unit)}:\n(?:\t.*\n?)*", re.M)
    mine = block.search(work)
    if not mine:
        return head
    if unit.startswith("auto/") or not block.search(head):
        a, z = next((a, z) for s, a, z in automerge.ranges(mine[0].split("\n")) if s == ".text")
        head = (carve if rel else insert)(head, unit, a, z)
    return block.sub(lambda m: mine[0].rstrip("\n") + "\n", head, count=1)


def git(*args, text=None):
    return subprocess.run(["git", *args], cwd=ROOT, input=text, check=True, capture_output=True, text=True).stdout


def commit(unit, source, message, trailers):
    """Commit `unit` alone: units `add`ed but not yet `done` stay in the worktree only."""
    if not run(["git", "add", "--", *commit_paths(source)]):
        return False
    conf = "configure.py"
    text = (ROOT / conf).read_text()
    others = registered(text) - registered(git("show", f"HEAD:{conf}")) - {unit}
    if others:
        staged = {conf: "".join(l for l in text.splitlines(True) if not registered(l) & others)}
        doc = "docs/EQUIVALENT.md"
        if (ROOT / doc).exists():
            heads = tuple(f"| `{o}` |" for o in others)
            staged[doc] = "".join(l for l in (ROOT / doc).read_text().splitlines(True) if not l.startswith(heads))
        for name, rel in (("splits.txt", False), ("splits_rel.txt", True)):
            path = f"config/GCNE7D/{name}"
            if (ROOT / path).exists():
                staged[path] = own_splits(git("show", f"HEAD:{path}"), (ROOT / path).read_text(), unit, rel)
        for path, content in staged.items():
            blob = git("hash-object", "-w", "--stdin", text=content).strip()
            git("update-index", "--cacheinfo", f"100644,{blob},{path}")
    trailer = [a for t in trailers for a in ("--trailer", t)]
    return run(["git", "commit", "-q", "-m", message, *trailer])


def done(args):
    unit = unit_name(args.unit)
    source = source_of(CONFIGURE.read_text(), unit)
    if not build():
        sys.exit("matching build failed")
    funcs, data = measure(source)
    obj = ROOT / "build/GCNE7D/src" / Path(unit).with_suffix(".o")
    absent = not_in_object(funcs, audit_equiv.parse_obj(obj))
    if absent:
        sys.exit(f"nothing committed: not in {obj.relative_to(ROOT)} under the retail name "
                 '(not written, or lacking extern "C"?):\n  ' + "\n  ".join(absent))
    matched = all(p == 100 for _, _, p in funcs) and data == 100
    if matched:
        before = CONFIGURE.read_text()
        CONFIGURE.write_text(set_matching(before, unit, True))
        if not build():
            CONFIGURE.write_text(before)
            build()
            matched = False
            print("every function scores 100 but the link does not match: left Equivalent")
    else:
        CONFIGURE.write_text(set_matching(CONFIGURE.read_text(), unit, False))
    reasons = dict(r.split("=", 1) for r in args.reason)
    missing = [f"  {n} ({s} B, {p:.1f} %)" for n, s, p in funcs if p < 100 and n not in reasons]
    if missing:
        sys.exit("pass --reason fn=text for:\n" + "\n".join(missing))
    EQUIVALENT.write_text(rows(EQUIVALENT.read_text(), unit, funcs, reasons))
    if not matched:
        p = subprocess.run([sys.executable, "tools/audit_equiv.py", "--unit", unit, "-v"],
                           cwd=ROOT, capture_output=True, text=True)
        print("\n".join((p.stdout + p.stderr).splitlines()[-40:]))
    size = sum(s for _, s, _ in funcs)
    module = "main_rel" if unit.startswith(("rel/", "auto/")) else "main"
    message = f"{module}: {Path(unit).stem} {'matched' if matched else 'equivalent'} ({size} B)"
    if not commit(unit, source, message, args.trailer):
        sys.exit("commit failed")
    print("committed " + message)


def check(args):
    ok = build()
    linked = build("--non-matching")
    back = build()
    if not (ok and linked and back):
        sys.exit(f"matching {ok}, --non-matching {linked}, matching again {back}")
    print("both retail hashes green, --non-matching links")


def main():
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    sub = ap.add_subparsers(required=True)
    p = sub.add_parser("add")
    p.add_argument("dir")
    p.add_argument("start")
    p.add_argument("end")
    p.set_defaults(fn=add)
    p = sub.add_parser("done")
    p.add_argument("unit")
    p.add_argument("--reason", action="append", default=[], metavar="FN=TEXT")
    p.add_argument("--trailer", action="append", default=[])
    p.set_defaults(fn=done)
    sub.add_parser("check").set_defaults(fn=check)
    args = ap.parse_args()
    args.fn(args)


if __name__ == "__main__":
    main()
