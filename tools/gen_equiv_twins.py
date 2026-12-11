#!/usr/bin/env python3
"""Generate Equivalent hand units for exact twin groups that resisted matching.

For every group listed in TEMPLATES (src/rel/equiv_twins/<group>.tpl) this
reads the members from the find_twins report, verifies that every copy has the
same instruction stream (symbols and local labels ignored) and the same symbol
equality pattern, substitutes each copy's own symbols and writes one unit per
contiguous run of copies: src/rel/equiv_<address>.cpp.

    python3 tools/gen_equiv_twins.py              # dry run, report only
    python3 tools/gen_equiv_twins.py --write      # write sources
    python3 tools/gen_equiv_twins.py --write --integrate   # + splits/configure

Excluded copies: the weapons range (another worker owns it), copies already in
a hand-written or twin unit, and static initializers whose .ctors word is
already owned by another split. Run ninja + tools/find_twins.py first: the
report is the input.
"""

import argparse
import json
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
REPORT = ROOT / "build/GCNE7D/twins/report/rel_twins.json"
ASM = ROOT / "build/GCNE7D/main_rel/asm"
SPLITS = ROOT / "config/GCNE7D/splits_rel.txt"
CONFIGURE = ROOT / "configure.py"
SRC = ROOT / "src/rel"
TPL = SRC / "equiv_twins"

WEAPONS = (0x0B8F44, 0x0E3794)

SYM = re.compile(
    r"(\.L_[0-9A-F]+|\b(?:fn|lbl|jumptable)_[\w$]+\b|\b_[A-Za-z][\w$]*\b|\b__[\w$]+\b)")
LABEL = re.compile(r"^\.L_[0-9A-F]+:$")
# local branch labels and the compiler's register-save helpers are not part of
# the template: they are not data or call targets a copy can choose.
NOT_SUBST = re.compile(r"^(\.L_|_(?:save|rest)(?:gpr|fpr)_\d+$)")


def subst_refs(refs):
    return [r for r in refs if not NOT_SUBST.match(r)]


class Copy:
    def __init__(self, name, addr, unit):
        self.name, self.addr, self.unit = name, addr, unit
        self.size = 0
        self.instrs = []
        self.refs = []
        self.distinct = []
        self.ctors = None
        self.skip = None
        self.group = None
        self.tpl = None
        self.tpl_text = None

    @property
    def end(self):
        return self.addr + self.size

    def kind(self, i):
        s = self.distinct[i]
        if s.startswith("fn_"):
            return "fn"
        if s.startswith("lbl_") or s.startswith("jumptable_"):
            return "lbl"
        if s.startswith("__"):
            return "rt"
        if s.startswith("_"):
            return "helper"
        return "?"


def asm_path(fname, unit=None):
    """The asm file holding a function's retail block. The asm directory keeps
    stale files of units that were carved away, so a unit name from the report
    wins over the first file that mentions the function."""
    global _ASM_INDEX
    if unit:
        p = ASM / (re.sub(r"\.cpp$", "", unit) + ".s")
        if p.exists():
            return p
    if _ASM_INDEX is None:
        _ASM_INDEX = {}
        for p in ASM.rglob("*.s"):
            try:
                text = p.read_text(errors="ignore")
            except OSError:
                continue
            for m in re.finditer(r"^\.fn (\S+?),", text, re.M):
                _ASM_INDEX.setdefault(m[1], p)
    p = _ASM_INDEX.get(fname)
    if p is None:
        raise SystemExit(f"missing asm for {fname}; run ninja first")
    return p


_ASM_INDEX = None


def parse_function(fname, unit=None):
    """(instructions with symbols normalised, raw symbol occurrence list,
    .ctors word address if the unit's .ctors names fname)."""
    lines = asm_path(fname, unit).read_text().splitlines()
    inside = False
    instrs, refs = [], []
    ctor = None
    ctor_at = None
    section = None
    for line in lines:
        if m := re.match(r"# 0x([0-9A-F]+)\.\.0x[0-9A-F]+ \| size", line):
            ctor_at = int(m[1], 16)
        elif m := re.match(r"(?:\.section )?\.(ctors|text)\b", line):
            section = m[1]
        elif m := re.match(r"\.fn (\S+?),", line):
            inside = m[1] == fname
        elif inside and line.startswith(".endfn"):
            inside = False
        elif inside:
            text = re.sub(r"^/\*[^*]*\*/\s*", "", line).strip()
            if not text or LABEL.match(text):
                continue
            parts = text.split(None, 1)
            ops = parts[1] if len(parts) > 1 else ""
            instrs.append((parts[0], SYM.sub("SYM", ops)))
            refs += SYM.findall(ops)
        elif section == "ctors" and (m := re.match(r"\s*\.4byte (\S+)", line)):
            if m[1] == fname:
                ctor = ctor_at
            ctor_at += 4
    return instrs, refs, ctor


def pattern(refs):
    seen, out = {}, []
    for r in refs:
        out.append(seen.setdefault(r, len(seen)))
    return tuple(out)


def load_templates():
    """group example -> [(template file, reference function)], from each
    template's `//@ group:` and `//@ reference:` headers. A group may have
    several templates when its copies split into different symbol equality
    patterns (e.g. two vtables that are one in some copies)."""
    out = {}
    for p in sorted(TPL.glob("*.tpl")):
        text = p.read_text()
        g = re.search(r"^//@ group: (\S+)", text, re.M)
        r = re.search(r"^//@ reference: (\S+)", text, re.M)
        if g:
            out.setdefault(g[1], []).append((p.name, r[1] if r else None))
    return out


def load_group(example):
    if not REPORT.exists():
        raise SystemExit(f"missing {REPORT}; run ninja and tools/find_twins.py first")
    for g in json.loads(REPORT.read_text()):
        if g["example"] == example:
            return g
    raise SystemExit(f"group {example} not in the report")


def group_members(example):
    """(size, [(name, address, unit)]) of every copy. A committed manifest is
    written on the first run: once copies are carved the find_twins report no
    longer lists them, and the generator must stay repeatable."""
    manifest = TPL / "groups.json"
    data = json.loads(manifest.read_text()) if manifest.exists() else {}
    if example in data:
        return data[example]["size"], data[example]["members"]
    g = load_group(example)
    entry = {"size": g["size"],
             "members": [[n, a, u] for n, a, u, _ in g["functions"]]}
    data[example] = entry
    manifest.write_text(json.dumps(data, indent=1) + "\n")
    return entry["size"], entry["members"]


def current_owner(addr):
    """Name of the split unit whose .text range holds addr, or None."""
    for block in SPLITS.read_text().split("\n\n"):
        m = re.match(r"(\S+):", block)
        if not m:
            continue
        t = re.search(r"\.text\s+start:(0x\w+) end:(0x\w+)", block)
        if t and int(t[1], 16) <= addr < int(t[2], 16):
            return m[1]
    return None


def owned_ctors():
    """".ctors words already owned by a hand-written split (auto units are
    regenerated around the hand entries)."""
    owned = set()
    if SPLITS.exists():
        for block in SPLITS.read_text().split("\n\n"):
            m = re.match(r"(\S+):", block)
            if not m or m[1].startswith("auto/") or m[1].startswith("rel/equiv_"):
                continue
            for c in re.finditer(r"\.ctors\s+start:(0x\w+) end:(0x\w+)", block):
                owned |= set(range(int(c[1], 16), int(c[2], 16), 4))
    return owned


def collect(example, tpls):
    """tpls: [(template name, template text, reference function name)]."""
    size, members = group_members(example)
    copies = []
    for name, addr_s, unit in members:
        c = Copy(name, int(addr_s, 16), unit)
        c.size = size
        c.group = example
        # the manifest unit goes stale once a copy is carved; the split is
        # the current owner of the address and has the fresh asm file.
        c.instrs, c.refs, c.ctors = parse_function(name, current_owner(c.addr))
        c.refs = subst_refs(c.refs)
        c.distinct = list(dict.fromkeys(c.refs))
        copies.append(c)
    by_name = {c.name: c for c in copies}
    prepared = []
    for tpl_name, tpl_text, ref_name in tpls:
        nslots = len({m[1] for m in re.finditer(r"\$\{(s\d+)\}", tpl_text)})
        prepared.append((tpl_name, tpl_text, by_name.get(ref_name), nslots))
    bad = []
    for c in copies:
        for tpl_name, tpl_text, ref, nslots in prepared:
            if ref is None:
                continue
            if c.instrs != ref.instrs:
                continue
            if pattern(c.refs) != pattern(ref.refs):
                continue
            if len(c.distinct) != nslots:
                continue
            if any(c.kind(i) != ref.kind(i) for i in range(len(c.distinct))):
                continue
            c.tpl = tpl_name
            c.tpl_text = tpl_text
            break
        else:
            detail = []
            for tpl_name, tpl_text, ref, nslots in prepared:
                if ref is None:
                    detail.append(f"{tpl_name}: reference {ref} not in group")
                    continue
                if c.instrs != ref.instrs:
                    detail.append(f"{tpl_name}: instructions differ from {ref.name}")
                elif pattern(c.refs) != pattern(ref.refs):
                    detail.append(f"{tpl_name}: symbol equality pattern differs from {ref.name}")
                elif len(c.distinct) != nslots:
                    detail.append(f"{tpl_name}: {len(c.distinct)} symbols, template has {nslots}")
                else:
                    detail.append(f"{tpl_name}: symbol kinds differ from {ref.name}")
            bad.append(f"{c.name}: " + "; ".join(detail))
    if bad:
        raise SystemExit(f"{example}:\n  " + "\n  ".join(bad))
    # exclusions
    ctors = owned_ctors()
    allow_weapons = any("//@ weapons: allow" in t[1] for t in prepared)
    for c in copies:
        owner = current_owner(c.addr)
        if c.addr < WEAPONS[1] and c.end > WEAPONS[0] and not allow_weapons:
            c.skip = "weapons range"
        elif owner and not owner.startswith("auto/") and not owner.startswith("rel/equiv_"):
            c.skip = f"already in {owner}"
        elif example == "fn_1_2407D4" and c.ctors is None:
            c.skip = "no .ctors word found"
        elif c.ctors is not None and c.ctors in ctors:
            c.skip = f".ctors {c.ctors:#x} already owned"
    return copies, nslots


def expand(tpl_text, c):
    text = tpl_text.replace("${name}", c.name)
    for i, sym in enumerate(c.distinct, 1):
        text = text.replace(f"${{s{i}}}", sym)
    if "${" in text:
        raise SystemExit(f"unexpanded placeholder for {c.name}")
    return text


def runs(copies):
    """One unit per copy. Adjacent copies could share a unit, but a shared unit
    would need per-copy scoping of the template's types and externs; separate
    contiguous carves are equivalent and keep each unit readable."""
    return [[c] for c in sorted(copies, key=lambda c: c.addr)]


def unit_name(c):
    return f"equiv_{c.addr:06x}"


def main():
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--write", action="store_true", help="write the unit sources")
    ap.add_argument("--integrate", action="store_true",
                    help="with --write: add splits and configure entries")
    ap.add_argument("groups", nargs="*", help="only these group examples")
    args = ap.parse_args()

    templates = load_templates()
    all_copies, units, skipped = [], [], []
    for example, entries in templates.items():
        if args.groups and example not in args.groups:
            continue
        tpls = [(name, (TPL / name).read_text(), ref) for name, ref in entries]
        copies, nslots = collect(example, tpls)
        all_copies += copies
        skipped += [c for c in copies if c.skip]
        for run in runs([c for c in copies if not c.skip]):
            units.append((run, run[0].tpl_text))

    print(f"{len(all_copies)} copies, {len(units)} units, {len(skipped)} skipped")
    for c in skipped:
        print(f"  skip {c.name} @{c.addr:#x} ({c.group}): {c.skip}")

    if not args.write:
        for run, _ in units:
            print(f"  {unit_name(run[0])}: " +
                  ", ".join(f"{c.name}@{c.addr:#x}" for c in run))
        return

    lines = []
    for run, tpl_text in units:
        name = unit_name(run[0])
        body = "\n".join(expand(tpl_text, c) for c in run)
        header = (f"// Generated by tools/gen_equiv_twins.py from "
                  f"src/rel/equiv_twins/{run[0].tpl} -- do not edit.\n"
                  f"// Equivalent twin copies: " +
                  ", ".join(f"{c.name} @{c.addr:#X}" for c in run) + "\n")
        (SRC / f"{name}.cpp").write_text(header + body)
        lines.append(f"rel/{name}.cpp:")
        lines.append(f"\t.text       start:0x{run[0].addr:08X} end:0x{run[-1].end:08X}")
        if run[0].ctors is not None:
            lines.append(f"\t.ctors      start:0x{run[0].ctors:08X} "
                         f"end:0x{run[0].ctors + 4:08X}")
        lines.append("")
        print(f"  wrote src/rel/{name}.cpp ({len(run)} functions)")
    (ROOT / "build/equiv_twins_splits.txt").parent.mkdir(parents=True, exist_ok=True)
    (ROOT / "build/equiv_twins_splits.txt").write_text("\n".join(lines))
    print("splits block: build/equiv_twins_splits.txt")

    if args.integrate:
        integrate(units)


def integrate(units):
    """Insert the units into splits_rel.txt and configure.py (idempotent)."""
    splits = SPLITS.read_text()
    conf = CONFIGURE.read_text()
    added_s = added_c = 0
    for run, _ in units:
        name = unit_name(run[0])
        entry = f"rel/{name}.cpp:"
        if entry not in splits:
            block = [entry,
                     f"\t.text       start:0x{run[0].addr:08X} end:0x{run[-1].end:08X}"]
            if run[0].ctors is not None:
                block.append(f"\t.ctors      start:0x{run[0].ctors:08X} "
                             f"end:0x{run[0].ctors + 4:08X}")
            splits = splits.rstrip("\n") + "\n\n" + "\n".join(block) + "\n"
            added_s += 1
        line = f'            Equivalent("rel/{name}.cpp"),'
        if line not in conf:
            anchor = '            Equivalent("rel/rel_a5ed0.cpp"),'
            if anchor not in conf:
                raise SystemExit("configure.py anchor not found")
            conf = conf.replace(anchor, anchor + "\n" + line, 1)
            added_c += 1
    SPLITS.write_text(splits)
    CONFIGURE.write_text(conf)
    print(f"integrated: {added_s} splits entries, {added_c} configure entries")


if __name__ == "__main__":
    main()
