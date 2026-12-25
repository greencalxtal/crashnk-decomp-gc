#!/usr/bin/env python3
"""The mechanical half of a decomp job, on the worktree this file is in.

    unit.py add <dir> <start> <end> [<start> <end> ...]   # carve, register, stub the source
    unit.py done <unit> [<unit> ...] [--reason fn=text ...] [--diff-ok fn=text ...] [--trailer "Key: value"]
    unit.py check                     # both final builds, then back to matching

`add rel 0x1234 0x1300` is `rel/rel_1234.cpp`; any other <dir> is a DOL folder
(`add cri 0x801A5BD8 0x801A5C8C` is `cri/cri_801a5bd8.cpp`); `add auto 0x1a0b04
0x1a0c00` is the carved REL unit `auto/tu_1a0b04.cpp` in src/rel/auto/.  `done` builds,
reads report.json, promotes a unit that matches to `Object(Matching, ...)`,
otherwise keeps it `Equivalent` and writes one docs/EQUIVALENT.md row per
non-matching function, audits it, runs it against the retail code (tools/diffcheck)
and commits.  The row of a function diffcheck finds the same needs no `--reason`: it
gets the measured difference.  A unit whose object lacks one of its functions, that
has a function diffcheck cannot test (or much shorter than retail) and no reason for
it, or for which it reports a DIFF, is refused; the others given with it are still
committed.  `--diff-ok fn=text` accepts the DIFF of one function, a proven harness
artefact; the text goes into its row.  Give `add` and `done` several units at once:
they share the build.
"""
import argparse
import json
import re
import subprocess
import sys
import tempfile
from pathlib import Path

import automerge

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import ai_instr_align as align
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


def insert_block(text, unit, lines):
    """splits.txt with a block of `lines` (no .text range) before the first block at a higher address."""
    blocks = text.rstrip("\n").split("\n\n")
    starts = [a for _, a, _ in automerge.ranges(lines)]
    if not starts:
        sys.exit(f"{unit} has no section ranges")
    at = len(blocks)
    for i, block in enumerate(blocks):
        if block.startswith(unit + ":"):
            sys.exit(f"{unit} is already in the splits file")
        below = [a for _, a, _ in automerge.ranges(block.split("\n"))]
        if below and min(below) > min(starts):
            at = min(at, i)
    blocks.insert(at, "\n".join([unit + ":", *lines]))
    return "\n\n".join(blocks) + "\n"


def address(unit):
    """The address in a unit name (rel_1234, tu_0a1234, ig_800e5cb8), or None."""
    m = re.search(r"_([0-9A-Fa-f]+)\.cp?p?$", unit)
    return int(m[1], 16) if m else None


def register(text, unit):
    """configure.py with `unit` in its folder's list by address, so parallel workers insert at
    different places; auto/ ones live in src/rel."""
    if f'"{unit}"' in text:
        return text
    lines = text.split("\n")
    entry = re.compile(rf'^(\s*)(?:Object\(\w+, |Equivalent\()"{unit.split("/")[0]}/.*\),\s*$')
    listed = [i for i, l in enumerate(lines) if entry.match(l)]
    if not listed:
        sys.exit(f"no unit of {unit.split('/')[0]}/ in configure.py: register {unit} by hand")
    here = address(unit)
    at = [(a, i) for i in listed if (a := address(lines[i].split('"')[1])) is not None]
    # after the closest lower address (the list is not wholly sorted)
    last = max([x for x in at if here is not None and x[0] < here], default=(0, listed[-1]))[1]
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


def rows(text, unit, funcs, reasons, waived={}):
    """EQUIVALENT.md with one up-to-date row per non-matching function of `unit`."""
    for name, size, pct in funcs:
        head = f"| `{unit}` | `{name}` |"
        old = re.compile(rf"^{re.escape(head)}.*\n", re.M)
        why = [reasons[name]] if pct < 100 and name in reasons else []
        if name in waived:
            why.append(f"diffcheck DIFF is a harness artefact: {waived[name]}")
        row = f"{head} {size} | {pct:.1f} | {'; '.join(why)} |\n" if why else ""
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


def show(cmd, tail=40):
    """Run a checker and print the end of its output; its findings do not stop the commit."""
    p = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True)
    print("\n".join((p.stdout + p.stderr).splitlines()[-tail:]))


def diffcheck(units):
    """{(unit, function): (state, why)} with state same, different or untestable;
    None if diffcheck itself did not finish."""
    with tempfile.TemporaryDirectory() as tmp:
        out = Path(tmp) / "diff.json"
        show([sys.executable, "tools/diffcheck/run.py", "--no-build", "--jobs", "4", "--json", str(out),
              *(a for u in units for a in ("--unit", u))])
        if not out.exists():
            return None
        return {(r["unit"], r["function"]): (r["state"], r.get("reason", "")) for r in json.loads(out.read_text())}


def measured_reason(source, name):
    """The row text of a function that diffcheck finds the same: how its instructions differ.
    None when the C is much shorter than retail: a branch the random inputs never took may be missing."""
    ours, retail = (align.disassemble(obj, name) for obj in align.find_objects(source, "GCNE7D"))
    n = align.compute_summary(ours, retail, align.needleman_wunsch(ours, retail))["counts"]
    if len(retail) - len(ours) > max(4, len(retail) / 10):
        return None
    parts = [(n["regswap"], "differ in registers"), (n["opcode_match"], "in operands"),
             (n["mismatch"], "in opcode"), (n["compiled_only"], "extra"), (n["target_only"], "missing")]
    return (f"measured: {n['exact']} of {len(retail)} retail instructions equal, "
            + ", ".join(f"{k} {what}" for k, what in parts if k) + "; diffcheck same")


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
    if len(args.ranges) % 2:
        sys.exit("give <start> <end> pairs")
    values = [int(v, 16) for v in args.ranges]
    rel = args.dir in ("rel", "auto")
    splits = ROOT / "config/GCNE7D" / ("splits_rel.txt" if rel else "splits.txt")
    new_splits, configure = splits.read_text(), CONFIGURE.read_text()
    units = []
    for start, end in zip(values[::2], values[1::2]):
        unit = automerge.auto_block(start, end)[0] if args.dir == "auto" else f"{args.dir}/{args.dir}_{start:x}.cpp"
        carved = (carve if rel else insert)(new_splits, unit, start, end)
        if args.dir == "auto" and f'"{unit}"' in configure and carved != new_splits:
            sys.exit(f"{unit} is already registered with another range")
        new_splits, configure = carved, register(configure, unit)
        units.append((unit, start, end))
    # nothing is written until every range is accepted
    splits.write_text(new_splits)
    CONFIGURE.write_text(configure)
    sources = [ROOT / source_of(configure, unit) for unit, _, _ in units]
    for source, (_, start, end) in zip(sources, units):
        if not source.exists():
            source.parent.mkdir(parents=True, exist_ok=True)
            source.write_text(f"// {'main_rel' if rel else args.dir} unit .text 0x{start:X}-0x{end:X}\n")
    # configure.py alone reads a stale build/GCNE7D/config.json (dtk split output, REL units
    # missing); the objdiff.json target re-runs the split first, then configure.py.
    if not run(["ninja", "-j3", "objdiff.json"]):
        sys.exit("ninja objdiff.json failed after add: objdiff.json is stale")
    lost = [unit for unit, _, _ in units if f"{unit}:" not in splits.read_text()]
    if lost:
        sys.exit(f"{splits.name} lost the new blocks during the build: {' '.join(lost)}")
    print("\n".join(str(s.relative_to(ROOT)) for s in sources))
    print(f"(splits, configure.py) Add data ranges to {splits.name} for a unit that owns any.")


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
        text = [(a, z) for s, a, z in automerge.ranges(mine[0].split("\n")) if s == ".text"]
        if text:
            head = (carve if rel else insert)(head, unit, *text[0])
        else:  # e.g. an .init-only unit: its block goes at its lowest address
            head = insert_block(head, unit, mine[0].rstrip("\n").split("\n")[1:])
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
    if subprocess.run(["git", "diff", "--cached", "--quiet"], cwd=ROOT).returncode == 0:
        return "unchanged"  # nothing new for this unit: an earlier done already committed it
    trailer =[a for t in trailers for a in ("--trailer", t)]
    return run(["git", "commit", "-q", "-m", message, *trailer])


def promote(units):
    """The units whose link still matches as Object(Matching, ...); the rest go back to Equivalent."""
    if not units:
        return []
    before = CONFIGURE.read_text()
    text = before
    for unit in units:
        text = set_matching(text, unit, True)
    CONFIGURE.write_text(text)
    if build():
        return units
    CONFIGURE.write_text(before)
    if len(units) > 1:  # find the one that breaks the link
        return [u for unit in units for u in promote([unit])]
    if not build():
        sys.exit(f"the build still fails with {units[0]} back to Equivalent: nothing committed")
    print(f"{units[0]}: every function scores 100 but the link does not match: left Equivalent")
    return []


def done(args):
    names = list(dict.fromkeys(unit_name(u) for u in args.units))
    text = CONFIGURE.read_text()
    sources = {unit: source_of(text, unit) for unit in names}
    if not build():
        sys.exit("matching build failed")
    reasons = dict(r.split("=", 1) for r in args.reason)
    waived = dict(r.partition("=")[::2] for r in args.diff_ok)
    if not all(text.strip() for text in waived.values()):
        sys.exit("--diff-ok needs fn=explanation")
    measured, refused = {}, []
    for unit in names:
        funcs, data = measure(sources[unit])
        obj = ROOT / "build/GCNE7D/src" / Path(unit).with_suffix(".o")
        absent = not_in_object(funcs, audit_equiv.parse_obj(obj))
        if absent:
            refused.append(f"{unit} not committed: not in {obj.relative_to(ROOT)} under the retail name "
                           '(not written, or lacking extern "C"?):\n  ' + "\n  ".join(absent))
        else:
            measured[unit] = funcs, data
    for unit in measured:
        CONFIGURE.write_text(set_matching(CONFIGURE.read_text(), unit, False))
    matched = promote([u for u, (funcs, data) in measured.items() if data == 100 and all(p == 100 for _, _, p in funcs)])
    ready = list(measured)
    equivalent = [u for u in ready if u not in matched]
    for unit in equivalent:
        show([sys.executable, "tools/audit_equiv.py", "--unit", unit, "-v"])
    states = diffcheck(equivalent) if equivalent else {}
    if states is None:
        refused.append("not committed, diffcheck did not finish:\n  " + "\n  ".join(equivalent))
        ready = [u for u in ready if u in matched]
        states = {}
    different = {k for k, (state, _) in states.items() if state == "different"}
    for unit in list(ready):
        names = {n for n, _, _ in measured[unit][0]}
        bad = sorted(f for u, f in different if u == unit and not (f in waived and f in names))
        if bad:
            refused.append(f"{unit} not committed: diffcheck DIFF, fix the C "
                           "(a proven harness artefact: --diff-ok fn=explanation):\n  " + "\n  ".join(bad))
            ready.remove(unit)
            continue
        missing = []
        for name, size, pct in measured[unit][0]:
            if pct == 100 or name in reasons:
                continue
            state, why = states.get((unit, name), ("untestable", "not run"))
            text = measured_reason(sources[unit], name) if state == "same" else None
            if text:
                reasons[name] = text
                print(f"{name} ({size} B, {pct:.1f} %) {text}")
            elif state == "same":
                missing.append(f"  {name} ({size} B, {pct:.1f} %): the C is over 10 % shorter than retail, is a branch missing?")
            elif state != "different":  # that one is waived, or refused above
                missing.append(f"  {name} ({size} B, {pct:.1f} %): {why}")
        if missing:
            refused.append(f"{unit} not committed: not proven, compare these with the asm "
                           "and pass --reason fn=text:\n" + "\n".join(missing))
            ready.remove(unit)
            continue
        mine = {f: t for f, t in waived.items() if (unit, f) in different}
        EQUIVALENT.write_text(rows(EQUIVALENT.read_text(), unit, measured[unit][0], reasons, mine))
    for unit in ready:
        size = sum(s for _, s, _ in measured[unit][0])
        module = "main_rel" if unit.startswith(("rel/", "auto/", "rel_runtime/")) else "main"
        message = f"{module}: {Path(unit).stem} {'matched' if unit in matched else 'equivalent'} ({size} B)"
        made = commit(unit, sources[unit], message, args.trailer)
        if made is False:
            refused.append(f"{unit} not committed: git commit failed (the other units are committed)")
        elif made == "unchanged":
            print(f"nothing new to commit for {unit} (HEAD already has it): {message}")
        else:
            print("committed " + message)
    if refused:
        sys.exit("\n".join(refused))


def check(args):
    ok = build()
    linked = build("--non-matching")
    back = build()
    if not (ok and linked and back):
        sys.exit(f"matching {ok}, --non-matching {linked}, matching again {back}")
    print("both retail hashes green, --non-matching links")


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(required=True)
    p = sub.add_parser("add")
    p.add_argument("dir")
    p.add_argument("ranges", nargs="+", metavar="start end")
    p.set_defaults(fn=add)
    p = sub.add_parser("done")
    p.add_argument("units", nargs="+", metavar="unit")
    p.add_argument("--reason", action="append", default=[], metavar="FN=TEXT")
    p.add_argument("--diff-ok", action="append", default=[], metavar="FN=TEXT")
    p.add_argument("--trailer", action="append", default=[])
    p.set_defaults(fn=done)
    sub.add_parser("check").set_defaults(fn=check)
    args = ap.parse_args()
    args.fn(args)


if __name__ == "__main__":
    main()
