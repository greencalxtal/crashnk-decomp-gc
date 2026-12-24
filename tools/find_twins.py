#!/usr/bin/env python3
"""Twin functions: same instructions once symbols and labels are ignored.

    python3 tools/find_twins.py                  # list and rank the groups
    python3 tools/find_twins.py --near           # report near twins (edit distance)
    python3 tools/find_twins.py --template FN    # start a template from FN
    python3 tools/find_twins.py --apply          # adopt the copies of templates

Run `ninja` first: the input is dtk's disassembly under build/GCNE7D.

A template (src/rel/twins/*.tpl, src/ig/twins/*.tpl) is the source of one
solved function with its name and symbols replaced by $name, $s1, $s2...
(symbols numbered by first use in the retail code). --apply writes every
function of a module that has the same instructions as a template's reference,
and still belongs to an auto unit, to config/GCNE7D/twins.txt and to the
module's splits and symbols (splits.txt/symbols.txt for the DOL,
splits_rel.txt/symbols_rel.txt for the REL). configure.py turns the manifest
into one source per unit under build/GCNE7D/twins/. Usage notes:
docs/PIPELINE.md.
"""

import argparse
import bisect
import collections
import json
import re
import string
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
BUILD = ROOT / "build/GCNE7D"
CONFIG = ROOT / "config/GCNE7D"
MANIFEST = CONFIG / "twins.txt"
SYMBOLS_REL = CONFIG / "symbols_rel.txt"
SYMBOLS_DOL = CONFIG / "symbols.txt"
SPLITS_REL = CONFIG / "splits_rel.txt"
SPLITS_DOL = CONFIG / "splits.txt"
TEMPLATES = [ROOT / "src/rel/twins", ROOT / "src/ig/twins"]
SOURCES = BUILD / "twins"
OUT = BUILD / "twins/report"
PREFIX = "rel/twins/"
DOL_PREFIX = "main/twins/"
TWIN_PREFIXES = (PREFIX, DOL_PREFIX)


# --- disassembly ------------------------------------------------------------

class Function:
    def __init__(self, name, scope, unit):
        self.name, self.scope, self.unit = name, scope, unit
        self.section = ".text"      # .text or .init in the DOL
        self.code = []              # instruction text
        self.labels = {}            # local label -> instruction index
        self.address = None

    @property
    def size(self):
        return 4 * len(self.code)


class Module:
    def __init__(self, name, asm_dir, units):
        self.name = name
        self.functions = []
        self.objects = {}           # (unit, name) -> (section, address, size)
        self.globals = {}           # name -> (section, address, size)
        self.scopes = {}            # name -> "global" / "local" / "weak"
        self.ctors = []             # (address, symbol) of .ctors words
        self.extab = set()          # functions with a retail exception table
        self.data_refs = []         # (unit, symbol expression) of .4byte words
        for unit in units:
            self._read(asm_dir, re.sub(r"\.(c|cpp|cp)$", "", unit["name"], flags=re.I))
        self.functions.sort(key=lambda f: f.address)

    def _read(self, asm_dir, unit):
        function = header = None
        section = range_start = None
        ctor_at = 0
        extabindex = []
        for line in (asm_dir / f"{unit}.s").read_text().splitlines():
            if line.startswith("/*"):
                m = re.match(r"/\* ([0-9A-F]+) [0-9A-F]+ .*?\*/\t(.*)", line)
                if function is not None and m:
                    if function.address is None:
                        function.address = int(m[1], 16)
                    function.code.append(m[2].strip())
            elif line.startswith(".fn "):
                name, scope = line[4:].rsplit(", ", 1)
                function = Function(name.strip('"'), scope, unit)
                function.section = section or ".text"
                self.scopes[function.name] = scope
            elif line.startswith(".endfn"):
                self.functions.append(function)
                function = None
            elif m := re.match(r"# 0x([0-9A-F]+)\.\.0x[0-9A-F]+ \| size", line):
                range_start = int(m[1], 16)
            elif m := re.match(r"# \.(\w+):0x[0-9A-F]+ \| 0x([0-9A-F]+) \| size: 0x([0-9A-F]+)", line):
                header = (m[1], int(m[2], 16), int(m[3], 16))
            elif m := re.match(
                    r"(?:\.section\s+)?\.?(text|ctors|dtors|rodata|data|bss|sdata2?|sbss2?|init|extab|extabindex)\b",
                    line):
                section = "." + m[1]
                ctor_at = range_start
            elif m := re.match(r"\.obj (\"[^\"]+\"|[^,]+), (\w+)", line):
                name = m[1].strip('"')
                self.objects[unit, name] = header
                self.scopes[name] = m[2]
                if m[2] != "local":
                    self.globals[name] = header
            elif function is not None and line.startswith(".L"):
                function.labels[line.rstrip(":")] = len(function.code)
            elif section == ".ctors" and (m := re.match(r"\s+\.4byte (\S+)", line)):
                self.ctors.append((ctor_at, m[1]))
                ctor_at += 4
            elif section == ".extabindex" and (m := re.match(r"\s+\.4byte (\S+)", line)):
                extabindex.append(m[1])
            elif m := re.match(r"\s+\.4byte ([A-Za-z_@\"].*)", line):
                self.data_refs.append((unit, m[1].strip()))
        self.ctors.sort()
        # extabindex entries are (function, size, exception table) triples
        self.extab.update(extabindex[::3])

    def resolve(self, unit, expression):
        """(section, address) of `symbol[+0xN]` seen from `unit`, if data."""
        m = re.match(r"\"?([^\"+\-]+)\"?([+\-]0x[0-9A-Fa-f]+)?$", expression)
        if not m:
            return None
        found = self.objects.get((unit, m[1])) or self.globals.get(m[1])
        return found and (found[0], found[1] + int(m[2] or "0", 16))


_MODULES = {}


def reference_names(function, module_name):
    """Names a template may cite `function` by. Adopting a static initializer
    renames it to __sinit_<unit>_cpp, so its original address name stays valid."""
    yield function.name
    if module_name == "rel" and function.name.startswith("__sinit_"):
        yield f"fn_1_{function.address:X}"


def load(module):
    if module not in _MODULES:
        config = json.loads((BUILD / "config.json").read_text())
        if module == "rel":
            units = next(m for m in config["modules"] if m["name"] == "main_rel")["units"]
            _MODULES[module] = Module("rel", BUILD / "main_rel/asm", units)
        else:
            _MODULES[module] = Module("dol", BUILD / "asm", config["units"])
    return _MODULES[module]


REGISTER = re.compile(r"(r\d+|f\d+|qr\d|cr\d([a-z]{2})?|lt|gt|eq|un|so|sp|rtoc)$")
NUMBER = re.compile(r"-?(0x[0-9a-fA-F]+|\d+)(\(r\d+\))?$")
SYMBOL = re.compile(
    r"(?P<sym>\"[^\"]*\"|[^@(+\-]+)(?P<add>[+\-]0x[0-9A-Fa-f]+)?"
    r"(?P<kind>@\w+)?(?P<base>\(r\d+\))?$")
OPERANDS = re.compile(r", (?=(?:[^\"]*\"[^\"]*\")*[^\"]*$)")
# compiler helpers are part of the code shape, not a choice of the source
KEPT = ("_savegpr", "_restgpr", "_savefpr", "_restfpr")


def normalize(function):
    """(key, symbols): the instructions without symbols and label names, and
    every symbol operand (`name[+addend]`) in order of appearance."""
    key, symbols = [], []
    for index, text in enumerate(function.code):
        mnemonic, _, operands = text.partition(" ")
        out = []
        for op in OPERANDS.split(operands) if operands else []:
            if op in function.labels:
                out.append(f"L{function.labels[op] - index:+d}")
            elif mnemonic.startswith(".") or NUMBER.match(op) or REGISTER.match(op):
                out.append(op)
            elif (m := SYMBOL.match(op)) and not m["sym"].startswith(KEPT):
                symbols.append(m["sym"].strip('"') + (m["add"] or ""))
                out.append(f"S{m['kind'] or ''}{m['base'] or ''}")
            else:
                out.append(op)
        key.append(f"{mnemonic} {', '.join(out)}")
    return "\n".join(key), symbols


def unique(items):
    return list(dict.fromkeys(items))


def matched_names(module):
    """Functions objdiff scores 100 % in the current report."""
    report = json.loads((BUILD / "report.json").read_text())
    prefix = "main_rel/" if module == "rel" else "main/"
    return {
        (unit["name"].removeprefix(prefix), f["name"])
        for unit in report["units"]
        if unit["name"].startswith(prefix)
        for f in unit.get("functions", [])
        if f.get("fuzzy_match_percent") == 100
    }


def group(functions):
    groups = collections.defaultdict(list)
    for function in functions:
        groups[normalize(function)[0]].append(function)
    return list(groups.values())


# --- listing ----------------------------------------------------------------

def listing(module_name):
    module = load(module_name)
    matched = matched_names(module_name)
    by_name = {}
    for other in sorted(("rel", "dol"), key=lambda n: n != module_name):
        for f in load(other).functions:
            for name in reference_names(f, other):
                by_name.setdefault(name, f)
    templated = {normalize(by_name[t.reference])[0]
                 for t in templates().values()
                 if t.reference and t.reference in by_name}

    rows = []
    for members in group(module.functions):
        if len(members) < 2:
            continue
        done = [f for f in members if (f.unit, f.name) in matched]
        size = members[0].size
        open_ = [f for f in members if f not in done]
        rows.append({
            "size": size,
            "members": len(members),
            "matched": len(done),
            "unlock": size * len(open_),
            "template": normalize(members[0])[0] in templated,
            "example": open_[0].name if open_ else members[0].name,
            "solved_by": done[0].name if done else None,
            "functions": [[f.name, f"0x{f.address:X}", f.unit,
                           (f.unit, f.name) in matched] for f in members],
        })
    rows.sort(key=lambda r: (-r["unlock"], -r["size"]))
    unsolved = [r for r in rows if not r["matched"]]
    partial = [r for r in rows if r["matched"] and r["unlock"]]

    summary = [
        f"{module_name.upper()}: {len(module.functions)} functions, "
        f"{len(rows)} twin groups holding {sum(r['members'] for r in rows)} functions, "
        f"{sum(r['size'] * (r['members'] - 1) for r in rows)} bytes of repeated copies",
        f"  candidates (unmatched copies of a matched function): "
        f"{sum(r['members'] - r['matched'] for r in partial)} functions, "
        f"{sum(r['unlock'] for r in partial)} bytes in {len(partial)} groups",
        f"  unsolved groups: {len(unsolved)}, {sum(r['unlock'] for r in unsolved)} bytes",
    ]

    def table(title, selected):
        lines = [title, f"{'unlock':>8} {'size':>6} {'copies':>6} {'matched':>7}  "
                 f"{'unmatched copies span':<23}  example"]
        for r in selected:
            solved = f"  (as {r['solved_by']})" if r["solved_by"] else ""
            spread = [int(f[1], 16) for f in r["functions"] if not f[3]]
            span = f"0x{min(spread):06X}..0x{max(spread):06X}" if spread else "-"
            lines.append(f"{r['unlock']:8} {r['size']:6} {r['members']:6} "
                         f"{r['matched']:7}  {span:<23}  {r['example']}{solved}")
        return lines

    OUT.mkdir(parents=True, exist_ok=True)
    (OUT / f"{module_name}_twins.txt").write_text("\n".join(
        summary
        + table("\nUnsolved groups, by the bytes solving one unlocks", unsolved)
        + table("\nGroups with a matched member and unmatched copies", partial)
        + table("\nFully matched groups", [r for r in rows if not r["unlock"]])
    ) + "\n")
    (OUT / f"{module_name}_twins.json").write_text(json.dumps(rows, indent=1))
    print("\n".join(summary))
    print("\n".join(table("  top unsolved groups:", unsolved[:10])))
    print(f"full list: {OUT.relative_to(ROOT)}/{module_name}_twins.{{txt,json}}\n")


# --- near band --------------------------------------------------------------
#
# The exact band groups functions whose normalized instructions are identical.
# The near band reports the ones that are a few edits away from a solved
# shape, so a function that is almost matched (a register allocation or one
# instruction off) is visible as a candidate for a hand-written unit. It only
# reports: a template cannot be applied to a function that is not identical.

def mnemonic_counts(code):
    return collections.Counter(text.partition(" ")[0] for text in code)


def solved_shapes(module_name, module):
    """One representative per normalized shape already solved in `module`:
    a matched function, or the reference of a template."""
    matched = matched_names(module_name)
    shapes = {}
    for function in module.functions:
        if (function.unit, function.name) in matched:
            shapes.setdefault(normalize(function)[0], function)
    by_name = {name: f for f in module.functions
               for name in reference_names(f, module_name)}
    for template in templates().values():
        function = by_name.get(template.reference)
        if function is not None:
            shapes.setdefault(normalize(function)[0], function)
    return list(shapes.values())


def edit_distance(a, b, limit):
    """Levenshtein distance between two instruction lists, None above limit.

    Common prefix and suffix are trimmed first and the DP is banded to
    |i - j| <= limit (Ukkonen), so a near miss costs O(len(a) * limit)."""
    n, m = len(a), len(b)
    if abs(n - m) > limit:
        return None
    start = 0
    while start < n and start < m and a[start] == b[start]:
        start += 1
    end = 0
    while end < n - start and end < m - start and a[n - 1 - end] == b[m - 1 - end]:
        end += 1
    a, b = a[start:n - end], b[start:m - end]
    n, m = len(a), len(b)
    if not n or not m:
        distance = n + m
        return distance if distance <= limit else None
    inf = limit + 1
    previous = [j if j <= limit else inf for j in range(m + 1)]
    for i in range(1, n + 1):
        low, high = max(1, i - limit), min(m, i + limit)
        current = [inf] * (m + 1)
        current[0] = i if i <= limit else inf
        best = current[0]
        item = a[i - 1]
        for j in range(low, high + 1):
            value = previous[j - 1] + (item != b[j - 1])
            if previous[j] + 1 < value:
                value = previous[j] + 1
            if current[j - 1] + 1 < value:
                value = current[j - 1] + 1
            current[j] = value
            if value < best:
                best = value
        if best > limit:
            return None
        previous = current
    return previous[m] if previous[m] <= limit else None


def near_listing(module_name, max_distance=8):
    """Write the unsolved functions within `max_distance` edits of a solved
    shape, ranked by distance then by the bytes the shape covers."""
    module = load(module_name)
    matched = matched_names(module_name)
    shapes = solved_shapes(module_name, module)
    reps = []
    for function in shapes:
        code = normalize(function)[0].split("\n")
        reps.append((code, function, mnemonic_counts(code)))
    reps.sort(key=lambda rep: len(rep[0]))
    lengths = [len(rep[0]) for rep in reps]
    solved_keys = {"\n".join(rep[0]) for rep in reps}

    unsolved = [f for f in module.functions if (f.unit, f.name) not in matched]
    rows, pairs = [], 0
    for members in group(unsolved):
        key = normalize(members[0])[0]
        if key in solved_keys:
            continue                    # exact twin of a solved shape: the exact band has it
        code = key.split("\n")
        counts = mnemonic_counts(code)
        best = None
        low = bisect.bisect_left(lengths, len(code) - max_distance)
        high = bisect.bisect_right(lengths, len(code) + max_distance)
        for rep_code, rep, rep_counts in reps[low:high]:
            pairs += 1
            # each edit changes the mnemonic multiset by at most 2
            if (len(code) + len(rep_code)
                    - 2 * sum(min(n, rep_counts[t]) for t, n in counts.items())
                    > 2 * max_distance):
                continue
            distance = edit_distance(code, rep_code, max_distance)
            if distance is not None and (best is None or distance < best[0] or (
                    distance == best[0] and rep.size > best[1].size)):
                best = (distance, rep)
        if best is None:
            continue
        distance, rep = best
        rows.append({
            "distance": distance,
            "size": members[0].size,
            "copies": len(members),
            "bytes": members[0].size * len(members),
            "solved": {"name": rep.name, "unit": rep.unit,
                       "address": f"0x{rep.address:X}"},
            "example": {"name": members[0].name, "unit": members[0].unit,
                        "address": f"0x{members[0].address:X}"},
            "functions": [[f.name, f"0x{f.address:X}", f.unit] for f in members],
        })
    rows.sort(key=lambda r: (r["distance"], -r["bytes"], -r["size"]))

    groups = collections.defaultdict(lambda: {"distance": 99, "bytes": 0, "copies": 0})
    for row in rows:
        g = groups[(row["solved"]["name"], row["solved"]["unit"])]
        g["distance"] = min(g["distance"], row["distance"])
        g["bytes"] += row["bytes"]
        g["copies"] += row["copies"]
    ranked = [{"solved": name, "unit": unit, **values}
              for (name, unit), values in
              sorted(groups.items(), key=lambda kv: (kv[1]["distance"], -kv[1]["bytes"]))]

    summary = [
        f"{module_name.upper()} near band (distance <= {max_distance}): "
        f"{len(unsolved)} unsolved functions, {len(shapes)} solved shapes, "
        f"{pairs} pairs within the size band",
        f"  {len(rows)} near shapes, {sum(r['copies'] for r in rows)} functions, "
        f"{sum(r['bytes'] for r in rows)} bytes",
    ]
    lines = [f"{'dist':>6} {'size':>6} {'copies':>6} {'bytes':>7}  "
             f"{'unsolved example (unit)':<44}  solved shape (unit)"]
    for row in rows[:40]:
        e, s = row["example"], row["solved"]
        lines.append(f"{row['distance']:6} {row['size']:6} {row['copies']:6} "
                     f"{row['bytes']:7}  {e['name'] + ' (' + e['unit'] + ')':<44}  "
                     f"{s['name']} ({s['unit']})")
    lines.append("\nBest solved shapes, by the near functions around them")
    lines.append(f"{'bytes':>7} {'copies':>6} {'dist':>6}  solved shape (unit)")
    for g in ranked[:20]:
        lines.append(f"{g['bytes']:7} {g['copies']:6} {g['distance']:6}  "
                     f"{g['solved']} ({g['unit']})")

    OUT.mkdir(parents=True, exist_ok=True)
    (OUT / f"{module_name}_near.txt").write_text(
        "\n".join(summary + [""] + lines) + "\n")
    (OUT / f"{module_name}_near.json").write_text(json.dumps(rows, indent=1))
    print("\n".join(summary))
    print("\n".join(lines[:14]))
    print(f"full list: {OUT.relative_to(ROOT)}/{module_name}_near.{{txt,json}}\n")


# --- templates and manifest -------------------------------------------------

class Template:
    """Directives are `//@ key: value` lines:

    reference  the solved function the template comes from
    cflags     compiler flag set for the twin units of this template (a name
               configure.py maps to one of its cflags_* lists, e.g. `speed`)
    pool       the function is the static initializer of the unit, and symbol
               $sN is the base of its .bss pool of `pad` + 12 bytes
    pool_global  name of the variant to use when other functions read the pool
    """

    def __init__(self, path):
        self.name = path.stem
        text = path.read_text()
        self.meta = dict(re.findall(r"^//@ (\w+):\s*(.*?)\s*$", text, re.M))
        self.body = re.sub(r"^//@.*\n", "", text, flags=re.M)
        self.reference = self.meta.get("reference")
        self.cflags = self.meta.get("cflags")
        self.used = {int(n) for n in re.findall(r"\$\{?s(\d+)", self.body)}
        self.pool = None
        if "pool" in self.meta:
            symbol, pad = self.meta["pool"].split()
            self.pool = (int(symbol.removeprefix("$s")), int(pad, 0))


def templates():
    return {p.stem: Template(p) for d in TEMPLATES for p in sorted(d.glob("*.tpl"))}


def canonical_stem(stem):
    """Manifest keys: the REL twins keep their bare stem (t_...), the DOL twins
    carry their unit path (main/twins/t_...). Both become unit paths here."""
    return stem if "/" in stem else f"{PREFIX}{stem}"


def manifest_stem(stem):
    """The key written back for a canonical stem (REL keys stay unchanged)."""
    return stem.removeprefix(PREFIX) if stem.startswith(PREFIX) else stem


def read_manifest():
    """{unit stem: [(template name, function name, {placeholder: value})]}"""
    units, stem = {}, None
    if MANIFEST.is_file():
        for line in MANIFEST.read_text().splitlines():
            if not line.strip() or line.startswith("#"):
                continue
            if not line.startswith("\t"):
                stem = canonical_stem(line.strip())
                units[stem] = []
                continue
            template, name, *args = line.split()
            units[stem].append((template, name, dict(a.split("=") for a in args)))
    return units


def write_manifest(units):
    lines = ["# Written by tools/find_twins.py --apply; configure.py reads it.",
             "# unit, then one line per function: template function sN=symbol..."]
    for stem, entries in sorted(units.items()):
        lines.append(manifest_stem(stem))
        for template, name, args in entries:
            values = [f"{k}={v}" for k, v in args.items()]
            lines.append("\t" + " ".join([template, name, *values]))
    MANIFEST.write_text("\n".join(lines) + "\n")


def unit_cflags():
    """{source name: cflags key} of the manifest units, from their templates.

    configure.py maps the key to one of its cflags_* lists (for example
    `speed` -> cflags_rel_speed). runs() keeps a unit's functions on one flag
    set, so a unit never mixes keys."""
    known = templates()
    out = {}
    for stem, entries in read_manifest().items():
        keys = {known[t].cflags for t, _, _ in entries if known[t].cflags}
        if len(keys) > 1:
            sys.exit(f"{stem}: templates disagree on cflags: {sorted(keys)}")
        if keys:
            out[f"{stem}.cpp"] = keys.pop()
    return out


def write_sources(out=SOURCES):
    """One source per manifest unit under `out`; returns the unit names."""
    known = templates()
    names = []
    for stem, entries in sorted(read_manifest().items()):
        parts = [f"// Generated from {MANIFEST.relative_to(ROOT).as_posix()} "
                 f"by tools/find_twins.py. Do not edit.\n"]
        # Every function here is a real retail function: nothing references
        # most of them, so keep the linker from deadstripping them (a dropped
        # unit is a hole in .text and the module hash fails).
        parts.append("#pragma force_active on\n")
        # The engine units are built with inlining off: keep a twin from being
        # inlined into a neighbouring copy of the same unit.
        if stem.startswith("main/"):
            parts.append("#pragma auto_inline off\n")
        # headers with statics must come before the first function
        entries = sorted(entries, key=lambda e: known[e[0]].pool is None)
        for template, function, args in entries:
            body = string.Template(known[template].body).substitute(args, name=function)
            parts.append(f"\n// {function}: {template}\n{body}")
        name = f"{stem}.cpp"
        path = Path(out) / name
        path.parent.mkdir(parents=True, exist_ok=True)
        text = "".join(parts)
        if not path.is_file() or path.read_text() != text:
            path.write_text(text)
        names.append(name)
    # The manifest is the only source of truth: the port build globs this
    # directory, so a stale unit from an older manifest would be compiled too
    # (duplicate definitions when a hand-written unit took the range over).
    wanted = {Path(n).name for n in names}
    for stale in sorted(Path(out).rglob("*.cpp")):
        if stale.name not in wanted:
            stale.unlink()
    return names


def body_of(function):
    """The source of `function` (a function body or a macro invocation) with
    its name and symbols replaced by ${name}, ${sN}."""
    name = function.name
    text = ""
    source = ROOT / "src" / f"{function.unit}.cpp"
    if source.is_file():
        text = source.read_text()
    m = re.search(rf"^[^\n;]*\b{re.escape(name)}\s*\([^;{{]*\{{", text, re.M)
    body = f"// write the body of {name} here\n"
    if m:
        depth, end = 1, m.end()
        while depth and end < len(text):
            depth += {"{": 1, "}": -1}.get(text[end], 0)
            end += 1
        body = text[m.start():end] + "\n"
    else:
        # a macro invocation names the function too (the engine shapes);
        # prefer the one where it is the first argument, i.e. the definition
        m = (re.search(rf"^[ \t]*\w+\([ \t]*{re.escape(name)}\b", text, re.M)
             or re.search(rf"^.*\b{re.escape(name)}\b.*$", text, re.M))
        if m:
            # the invocation may wrap over several lines: keep it whole
            lines = text[m.start():].split("\n")
            line = lines[0].strip()
            depth = line.count("(") - line.count(")")
            for extra in lines[1:]:
                if depth <= 0:
                    break
                line += " " + extra.strip()
                depth += extra.count("(") - extra.count(")")
            body = line + "\n"
    for number, symbol in enumerate(unique(normalize(function)[1]), 1):
        body = re.sub(rf"\b{re.escape(symbol)}\b", f"${{s{number}}}", body)
    return re.sub(rf"\b{re.escape(name)}\b", "${name}", body)


def skeleton(name):
    """Print a template for a matched function of a hand-written unit."""
    module = next((m for m in (load("rel"), load("dol"))
                   if any(f.name == name for f in m.functions)), None)
    function = next((f for f in module.functions if f.name == name), None) if module else None
    if function is None:
        sys.exit(f"{name}: not a function of the REL or the DOL")
    key, symbols = normalize(function)
    copies = [f for f in module.functions
              if f is not function and normalize(f)[0] == key]
    body = body_of(function)
    print(f"//@ reference: {name}")
    print(f"// {len(copies)} copies, {function.size} bytes each. Symbols: "
          + ", ".join(f"$s{i}={s}" for i, s in enumerate(unique(symbols), 1)))
    if function.unit.startswith("rel/"):
        header, tpl_dir = "include/rel/twins.h", "src/rel/twins"
    else:
        header, tpl_dir = "include/main/twins.h", "src/ig/twins"
    print(f"// Add the declarations and types it needs ({header}), then")
    print(f"// save as {tpl_dir}/<name>.tpl and run --apply.")
    print(body, end="")


# --- drafting templates for the engine shapes --------------------------------

# GMO macros: the first five parameters after NAME are declared by the macro,
# the sixth is the instance size, the rest are passed through (void*) casts.
GMO_MACROS = {
    "IG_GMO_INIT": (True, 9),           # (..., SIZE, CREATE, INIT)
    "IG_GMO_FIELDS": (True, 9),         # (..., SIZE, CREATE, FIELDS)
    "IG_GMO_FULL": (True, 13),          # (..., SIZE, ABS, A8..A12)
    "IG_GMO_FULL_NOSETUP": (False, 13),  # same, without the init call
}


def gmo_template(reference, line):
    """Expanded template text for a GMO macro invocation, or None."""
    m = re.match(r"(IG_GMO_\w+)\((.*)\)$", line.strip())
    if not m or m[1] not in GMO_MACROS:
        return None
    setup, _ = GMO_MACROS[m[1]]
    args = [a.strip() for a in m[2].split(", ")]
    slot, parent, hook, getmeta, string, size = args[1:7]
    trailing = args[7:]
    if (not re.fullmatch(r"\$\{s\d+\}", slot)
            or not re.fullmatch(r"\$\{s\d+\}", parent)
            or not re.fullmatch(r"\$\{s\d+\}", hook)
            or not re.fullmatch(r"\$\{s\d+\}", getmeta)
            or not re.fullmatch(r"\$\{s\d+\}", string)
            or not re.fullmatch(r"(0x[0-9A-Fa-f]+|\d+)", size)):
        return None
    if not re.fullmatch(r"(0|0x[0-9A-Fa-f]+|\d+|\$\{s\d+\})", trailing[0]):
        return None
    if not all(re.fullmatch(r"(0|\$\{s\d+\})", a) for a in trailing):
        return None

    def placeholder(sym):
        return re.fullmatch(r"\$\{s\d+\}", sym) is not None

    declared = []
    if setup:
        declared.append('extern "C" void ${s1}();')
    declared += [
        f'extern "C" igMetaObject* {slot};',
        f'extern "C" void {parent}(igMetaObject**);',
        f'extern "C" igU32 {hook}();',
        f'extern "C" igMetaObject* {getmeta}();',
        f'extern "C" char {string}[];',
    ]
    named = {slot, parent, hook, getmeta, string}
    for arg in trailing:
        if placeholder(arg) and arg not in named:
            declared.append(f'extern "C" char {arg}[];')
            named.add(arg)
    call_args = [f"(void*)({a})" if placeholder(a) else a for a in trailing]
    call_args[0] = trailing[0]     # ABS is passed without the cast
    body = "\n".join(declared + [
        f'extern "C" void ${{name}}(igMetaObject** out) {{',
        "    igMetaObject* v[2];",
        *(["    ${s1}();"] if setup else []),
        f"    fn_80057240(&v[0], {call_args[0]}, &{slot}, {parent}, {hook}, {getmeta}, {string}, {size},",
        "                " + ", ".join(call_args[1:]) + ");",
        "    IG_META_RETURN(v, out)",
        "}",
    ])
    return body + "\n"


def draft_templates():
    """Write a src/ig/twins template for every GMO-shaped group that has a
    matched member. Returns the paths written."""
    module = load("dol")
    matched = matched_names("dol")
    written = []
    for members in group(module.functions):
        done = [f for f in members if (f.unit, f.name) in matched]
        if not done:
            continue
        for function in done:
            body = gmo_template(function.name, body_of(function))
            if body is None:
                continue
            path = TEMPLATES[1] / f"auto_{function.address:08x}.tpl"
            text = (f"//@ reference: {function.name}\n"
                    f"// getMetaObject expanded from {function.name} so every symbol is a\n"
                    f"// placeholder. Generated by tools/find_twins.py --draft-templates.\n"
                    f'#include "ig/ig_twins.h"\n{body}')
            if not path.is_file() or path.read_text() != text:
                path.write_text(text)
            written.append(path)
            break
    return written


# --- adoption ---------------------------------------------------------------

class Candidate:
    def __init__(self, function, template, args):
        self.function, self.template, self.args = function, template, args
        self.ctors = self.bss = None        # (start, end) the unit takes over
        self.bss_symbols = []               # (address, name, scope)


def arguments(reference, copy, template, reference_module, copy_module):
    """Placeholder values for `copy`, or the reason it cannot use `template`."""
    ref_symbols = normalize(reference)[1]
    symbols = normalize(copy)[1]
    mapping = {}
    for ref, new in zip(ref_symbols, symbols):
        if mapping.setdefault(ref, new) != new:
            return "different symbol pattern"
    args = {}
    for number, ref in enumerate(unique(ref_symbols), 1):
        new = mapping[ref]
        if number in template.used:
            # Same instructions is not enough: a call target and a data word
            # are indistinguishable to normalize(), and a template that names
            # one as the other emits a declaration of the wrong kind.
            r = reference_module.resolve(reference.unit, ref)
            c = copy_module.resolve(copy.unit, new)
            if r is not None and c is not None and (r[0] == ".text") != (c[0] == ".text"):
                return f"symbol {number} changes kind ({r[0]} -> {c[0]})"
        if number in template.used:
            if re.search(r"[+\-]0x", new) or not re.match(r"[A-Za-z_]\w*$", new):
                return "operand is not a plain symbol"
            args[f"s{number}"] = new
        elif template.pool and number == template.pool[0]:
            continue
        elif new != ref:
            return f"symbol {number} differs and the template does not take it"
    return args


def references_into(module, ranges, owners):
    """For sorted, disjoint .bss `ranges`: offsets of each that code or data
    other than its owner refers to."""
    starts = [a for a, _ in ranges]
    found = collections.defaultdict(set)

    def note(address, owner):
        i = bisect.bisect_right(starts, address) - 1
        if i >= 0 and address < ranges[i][1] and owner is not owners[i]:
            found[i].add(address - ranges[i][0])

    for function in module.functions:
        for symbol in normalize(function)[1]:
            target = module.resolve(function.unit, symbol)
            if target and target[0] == "bss":
                note(target[1], function)
    for unit, expression in module.data_refs:
        target = module.resolve(unit, expression)
        if target and target[0] == "bss":
            note(target[1], None)
    return found


def bss_label(module_name, address):
    """Retail-style .bss name: the DOL labels are absolute lbl_8023..., the REL
    ones section-relative lbl_1_bss_...."""
    return f"lbl_{address:08X}" if module_name == "dol" else f"lbl_1_bss_{address:X}"


def static_pools(module, candidates, rejected):
    """Fill in the .ctors word and .bss block of the static initializers."""
    ctors = {name: address for address, name in module.ctors}
    pooled, dropped = [], set()
    for c in candidates:
        if not c.template.pool:
            if c.function.name in ctors:
                rejected.append((c, "it is a static initializer (.ctors names it) "
                                 "and the template emits none"))
                dropped.add(c)
            continue
        number, pad = c.template.pool
        symbol = unique(normalize(c.function)[1])[number - 1]
        target = module.resolve(c.function.unit, symbol)
        if not target or target[0] != "bss" or target[1] % 8:
            rejected.append((c, "pool base is not an 8-aligned .bss symbol"))
        elif c.function.name not in ctors:
            rejected.append((c, "no .ctors word names it"))
        else:
            word = ctors[c.function.name]
            c.ctors = (word, word + 4)
            c.bss = (target[1], target[1] + pad + 12)
            pooled.append(c)

    pooled.sort(key=lambda c: c.bss)
    for a, b in zip(pooled, pooled[1:]):
        if a.bss[1] > b.bss[0]:
            sys.exit(f"overlapping pools: {a.function.name}, {b.function.name}")
    used = references_into(module, [c.bss for c in pooled],
                           [c.function for c in pooled])
    for i, c in enumerate(pooled):
        _, pad = c.template.pool
        base = c.bss[0]
        floats = [base + pad + 4 * k for k in range(3)]
        if i in used:
            # other functions of the TU read the pool: globals with retail
            # labels, which mwcc pools exactly like the statics
            c.template = templates()[c.template.meta["pool_global"]]
            names = [bss_label(module.name, a) for a in floats]
            c.args = dict(zip(("epsilon", "max", "min"), names))
            c.bss_symbols = [(a, n, "global", 4) for a, n in zip(floats, names)]
            if pad:
                c.args["pad"] = bss_label(module.name, base)
                c.bss_symbols.insert(0, (base, c.args["pad"], "global", pad))
        else:
            c.bss_symbols = [
                (a, n, "local", 4) for a, n in
                zip(floats, ("sFloatEpsilon", "sFloatMax", "sFloatMin"))]
            if pad:
                c.bss_symbols.insert(0, (base, bss_label(module.name, base), "local", pad))
    return [c for c in candidates
            if c not in dropped and (not c.template.pool or c.bss)]


def runs(candidates):
    """Contiguous .text runs; a static initializer ends its run. Runs may cross
    old unit boundaries: one split then replaces several auto units."""
    out = []
    for c in sorted(candidates, key=lambda c: c.function.address):
        last = out[-1][-1] if out else None
        if (last and not last.template.pool
                and last.template.cflags == c.template.cflags
                and last.function.section == c.function.section
                and last.function.address + last.function.size == c.function.address):
            out[-1].append(c)
        else:
            out.append([c])
    return out


def signature(line, symbols):
    """(symbol, declaration shape) of one extern line, or None."""
    for symbol in sorted(symbols, key=len, reverse=True):
        if re.search(rf"\b{re.escape(symbol)}\b", line):
            return symbol, line.replace(symbol, "$", 1).strip()
    return None


def split_conflicts(grouped, known):
    """Split a run where one function's extern declarations contradict an
    earlier function's (same symbol declared with another type): generated
    units concatenate functions, so a symbol must keep one declaration."""
    out = []
    for run in grouped:
        pending = [run]
        while pending:
            run = pending.pop(0)
            seen, cut = {}, None
            for index, c in enumerate(run):
                body = string.Template(known[c.template.name].body).substitute(
                    c.args, name=c.function.name)
                for line in body.splitlines():
                    if not line.startswith("extern"):
                        continue
                    sig = signature(line, set(c.args.values()) | {c.function.name})
                    if sig is None:
                        continue
                    name, shape = sig
                    if name in seen and seen[name] != shape:
                        cut = index
                        break
                    seen[name] = shape
                if cut is not None:
                    break
            if cut is None or cut == 0:
                out.append(run)
            else:
                out.append(run[:cut])
                pending.insert(0, run[cut:])
    return out


SYMBOL_LINE = re.compile(r"(\S+) = \.(\w+):0x([0-9A-F]+); // (.*)$")


def edit_symbols(units, symbols=SYMBOLS_REL, module_name="rel"):
    """Name the static initializers and cut the .bss symbols at their pools."""
    text, bss = [], {}
    insert_at = None
    renames = {c.function.address: Path(stem).name
               for stem, run in units.items() for c in run if c.template.pool}
    for line in symbols.read_text().splitlines():
        m = SYMBOL_LINE.match(line)
        if m and m[2] == "text" and int(m[3], 16) in renames:
            stem = renames[int(m[3], 16)]
            line = (f"__sinit_{stem}_cpp = .text:0x{int(m[3], 16):08X}; "
                    f"// type:function size:0x30 scope:local")
        if m and m[2] == "bss":
            if insert_at is None:
                insert_at = len(text)
            size = re.search(r"size:0x([0-9A-F]+)", m[4])
            bss[int(m[3], 16)] = (line, int(size[1], 16) if size else 0)
        else:
            text.append(line)

    for run in units.values():
        for c in run:
            if not c.bss:
                continue
            start, end = c.bss
            starts = sorted(bss)
            low = bisect.bisect_left(starts, start)
            reach = 0
            for address in starts[max(low - 1, 0):bisect.bisect_left(starts, end)]:
                reach = max(reach, address + bss[address][1])
                if address >= start:
                    del bss[address]
                elif address + bss[address][1] > start:
                    sys.exit(f"a .bss symbol at 0x{address:X} crosses 0x{start:X}")
            for address, name, scope, size in c.bss_symbols:
                kind = "" if name.startswith("lbl_") else " data:float"
                align = " align:8" if address == start else ""
                bss[address] = (
                    f"{name} = .bss:0x{address:08X}; // type:object "
                    f"size:0x{size:X} scope:{scope}{align}{kind}", size)
            if reach > end and end not in bss:
                bss[end] = (f"{bss_label(module_name, end)} = .bss:0x{end:08X}; // "
                            f"type:object size:0x{reach - end:X}", reach - end)
    pos = insert_at if insert_at is not None else len(text)
    symbols.write_text("\n".join(text[:pos] + [bss[a][0] for a in sorted(bss)]
                                 + text[pos:]) + "\n")


def keep_gap_symbols(units, symbols=SYMBOLS_REL):
    """dtk takes a gap of under 8 bytes before an 8-aligned .bss split for
    padding and emits no object for it, so a symbol in the gap is lost. An
    align:4 hint on the following split keeps it."""
    addresses = sorted(int(m[3], 16) for line in symbols.read_text().splitlines()
                       if (m := SYMBOL_LINE.match(line)) and m[2] == "bss")
    splits = sorted((u[".bss"][0], u[".bss"][1], name)
                    for name, u in units.items() if ".bss" in u)
    for (_, end, _), (start, stop, name) in zip(splits, splits[1:]):
        inside = bisect.bisect_left(addresses, end)
        if (0 < start - end < 8 and start % 8 == 0
                and inside < len(addresses) and addresses[inside] < start):
            units[name][".bss"] = (start, stop, "align:4")


def auto_unit(module_name, unit):
    if module_name == "dol":
        return unit.startswith("auto_")
    return unit.startswith("auto/") and not (ROOT / "src/rel" / f"{unit}.cpp").is_file()


def twin_stem(module_name, address):
    """Unit path without .cpp: REL rel/twins/t_<offset>, DOL main/twins/t_<address>."""
    return (f"main/twins/t_{address:08x}" if module_name == "dol"
            else f"rel/twins/t_{address:06x}")


def symbols_path(module_name):
    return SYMBOLS_DOL if module_name == "dol" else SYMBOLS_REL


def splits_path(module_name):
    return SPLITS_DOL if module_name == "dol" else SPLITS_REL


def is_twin_unit(name):
    return name.startswith(TWIN_PREFIXES)


def write_result(module_name, units, manifest, header, manual, old):
    """Write the manifest, the symbols and the splits of an adoption."""
    import carve_rel

    write_manifest(manifest)
    pools = any(c.bss for run in units.values() for c in run)
    if pools:
        edit_symbols(units, symbols_path(module_name), module_name)

    if module_name == "rel":
        functions, objects, ctors = carve_rel.load_rel()
        cuts, order = carve_rel.tu_boundaries(functions, objects, ctors)
        auto = carve_rel.carve(order, cuts, ctors, functions, manual, old)
        everything = {**manual, **auto}
        keep_gap_symbols(everything)
        carve_rel.write_splits(header, everything)
    else:
        if pools:
            keep_gap_symbols(manual, symbols_path(module_name))
        carve_rel.write_splits(header, manual, splits_path(module_name))


def apply(module_name="rel", max_units=None, only_templates=()):
    import carve_rel

    module = load(module_name)
    known = templates()
    # a template's reference may be a function of either module
    by_name, owner = {}, {}
    for name in ("rel", "dol"):
        m = module if name == module_name else load(name)
        for f in m.functions:
            for alias in reference_names(f, name):
                by_name.setdefault(alias, f)
                owner.setdefault(alias, m)
    by_key = collections.defaultdict(list)
    for template in known.values():
        if template.reference is None:
            continue
        if template.reference not in by_name:
            sys.exit(f"{template.name}: no function {template.reference}")
        by_key[normalize(by_name[template.reference])[0]].append(template)

    candidates, rejected = [], []
    for function in module.functions:
        group_templates = by_key.get(normalize(function)[0])
        if not group_templates or not auto_unit(module_name, function.unit):
            continue
        if function.name in module.extab:
            # the split hands the function's extab/extabindex to its unit, but
            # template source has no exception handling to emit them
            rejected.append((Candidate(function, group_templates[0], {}),
                             "retail function has an exception table"))
            continue
        if function.section != ".text":
            # a C object emits .text only; it cannot fill .init
            rejected.append((Candidate(function, group_templates[0], {}),
                             f"function is in {function.section}"))
            continue
        # several templates may describe one group: an expanded one can take
        # the copies the first leaves
        args = "no template"
        for template in group_templates:
            args = arguments(by_name[template.reference], function, template,
                             owner[template.reference], module)
            if not isinstance(args, str):
                break
        c = Candidate(function, template, {} if isinstance(args, str) else args)
        if isinstance(args, str):
            rejected.append((c, args))
        else:
            candidates.append(c)
    if only_templates:
        candidates = [c for c in candidates if c.template.name in only_templates]
    candidates = static_pools(module, candidates, rejected)

    manifest = read_manifest()
    header, manual, old = carve_rel.parse_splits(splits_path(module_name))
    # a hand-written unit that now covers a twin unit takes over its functions
    others = [u[s] for n, u in manual.items() if not is_twin_unit(n)
              for s in (".text", ".init") if s in u]
    for name in [n for n in manual if is_twin_unit(n)]:
        mine = [u for s in (".text", ".init") if (u := manual[name].get(s))]
        if any(a < end and start < b for start, end in mine for a, b in others):
            del manual[name]
            del manifest[name.removesuffix(".cpp")]

    units = {}
    groups = split_conflicts(runs(candidates), known)
    if max_units is not None:
        # with a linker input limit, take the runs that adopt the most bytes first
        groups.sort(key=lambda run: (-sum(c.function.size for c in run),
                                     run[0].function.address))
        groups = groups[:max_units]
    for run in groups:
        stem = twin_stem(module_name, run[0].function.address)
        units[stem] = run
        manifest[stem] = [(c.template.name, c.function.name, c.args) for c in run]
        sections = {run[0].function.section: (
            run[0].function.address,
            run[-1].function.address + run[-1].function.size)}
        if run[-1].bss:
            sections[".ctors"] = run[-1].ctors
            sections[".bss"] = run[-1].bss
        manual[f"{stem}.cpp"] = sections

    if manifest != read_manifest():
        write_result(module_name, units, manifest, header, manual, old)
    adopted = [c for run in units.values() for c in run]
    print(f"added {len(adopted)} functions, "
          f"{sum(c.function.size for c in adopted)} bytes, in {len(units)} units; "
          f"manifest: {len(manifest)} units")
    for name, count in sorted(collections.Counter(
            c.template.name for c in adopted).items()):
        print(f"  {name}: {count}")
    reasons = collections.defaultdict(list)
    for c, reason in rejected:
        reasons[reason].append(c)
    for reason, group_ in reasons.items():
        print(f"rejected, {reason}: {len(group_)} functions, "
              f"{sum(c.function.size for c in group_)} bytes: "
              + " ".join(c.function.name for c in group_[:8]))
    if adopted:
        print("now run: python3 configure.py && ninja")


def main():
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    mode = ap.add_mutually_exclusive_group()
    mode.add_argument("--apply", action="store_true",
                      help="adopt the copies of every template")
    mode.add_argument("--template", metavar="FN",
                      help="print a template skeleton for a matched function")
    mode.add_argument("--sources", action="store_true",
                      help="only regenerate the sources from the manifest")
    mode.add_argument("--draft-templates", action="store_true",
                      help="write engine templates for the GMO-shaped groups")
    mode.add_argument("--near", action="store_true",
                      help="report unsolved functions a few edits from a solved shape")
    ap.add_argument("--near-distance", type=int, default=8, metavar="N",
                    help="with --near: maximum instruction edits (default 8)")
    ap.add_argument("--module", choices=["rel", "dol", "all"], default="all")
    ap.add_argument("--max-units", type=int, metavar="N",
                    help="with --apply: adopt at most N units, largest first")
    ap.add_argument("--template-only", action="append", default=[],
                    metavar="NAME",
                    help="with --apply: only adopt copies of this template")
    args = ap.parse_args()

    sys.path.insert(0, str(Path(__file__).resolve().parent))
    if args.apply:
        for name in ("rel", "dol") if args.module == "all" else (args.module,):
            apply(name, args.max_units, args.template_only)
    elif args.template:
        skeleton(args.template)
    elif args.near:
        for name in ("rel", "dol") if args.module == "all" else (args.module,):
            near_listing(name, args.near_distance)
    elif args.sources:
        print(f"{len(write_sources())} sources under {SOURCES.relative_to(ROOT)}")
    elif args.draft_templates:
        print(f"{len(draft_templates())} templates under {TEMPLATES[1].relative_to(ROOT)}")
    else:
        for name in ("rel", "dol") if args.module == "all" else (args.module,):
            listing(name)


if __name__ == "__main__":
    main()
