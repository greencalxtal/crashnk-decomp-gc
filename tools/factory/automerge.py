"""Resolve the mechanical merge conflicts that parallel workers cause.

Two workers that each add a unit next to the same neighbour conflict in
`configure.py` (one `Object(...)`/`Equivalent(...)` line each), in
`splits*.txt` (one unit block each) or in `symbols.txt`, though both
additions belong in the file.  `resolve()` runs after a failed merge made
with `merge.conflictStyle=diff3`: every hunk whose base side is empty takes
both sides (ours first, lines both sides added once), ordered by address
where every line of the hunk carries one.  Anything else (a hunk that edits
a line already in the base, a conflict in another file) is left alone and
`resolve()` returns False so the caller aborts the merge.  The gate decides
whether the union builds.

`splits*.txt` get a second chance (`merge_splits`): two workers that carve
different units out of the same `auto/tu_X` edit the same base block, so the
blocks are merged by name and the auto/ ones by address range.
"""
import re
import subprocess

FILES = re.compile(r"^(configure\.py|config/GCNE7D/(splits\w*|symbols\w*)\.txt)$")
SPLITS = re.compile(r"^config/GCNE7D/splits\w*\.txt$")
ADDR = re.compile(r"(?:0x)?([0-9A-Fa-f]{5,8})")
RANGE = re.compile(r"^\s+(\.\w+)\s+start:0x([0-9A-Fa-f]+)\s+end:0x([0-9A-Fa-f]+)")


def _git(repo, *args):
    return subprocess.run(["git", *args], cwd=repo, capture_output=True, text=True)


def _addr(line):
    m = ADDR.search(line)
    return int(m.group(1), 16) if m else None


def _union(ours, theirs):
    seen = set(ours)
    merged = ours + [l for l in theirs if l not in seen]
    # sort one-line entries (configure.py, symbols.txt); splits blocks (tab-
    # indented section lines, blank separators) keep ours-then-theirs order
    if all(l.strip() and not l.startswith("\t") for l in merged):
        keys = [_addr(l) for l in merged]
        if None not in keys and len(set(keys)) == len(keys):
            merged = [l for _, l in sorted(zip(keys, merged))]
    return merged


def resolve_text(text):
    """Return the text with every union-safe hunk resolved, or None."""
    out, lines, i = [], text.splitlines(keepends=True), 0
    while i < len(lines):
        if not lines[i].startswith("<<<<<<< "):
            out.append(lines[i])
            i += 1
            continue
        part, cur, i = {"ours": [], "base": [], "theirs": []}, "ours", i + 1
        while i < len(lines) and not lines[i].startswith(">>>>>>> "):
            l = lines[i]
            if l.startswith("||||||| "):
                cur = "base"
            elif l.startswith("=======") and l.rstrip("\n") == "=======":
                cur = "theirs"
            else:
                part[cur].append(l)
            i += 1
        if i == len(lines) or part["base"]:
            return None
        i += 1
        out.extend(_union(part["ours"], part["theirs"]))
    return "".join(out)


def parse_splits(text):
    """splits*.txt as (Sections header, {unit: its section lines}), or None."""
    header, units = "", {}
    for block in re.split(r"\n\s*\n", text.strip("\n")):
        name, *lines = block.split("\n")
        if name == "Sections:":
            header = block
        elif name.endswith(":") and not name.startswith("\t") and name[:-1] not in units:
            units[name[:-1]] = lines
        else:
            return None
    return header, units


def ranges(lines):
    """[(section, start, end)] of one unit block."""
    return [(m[1], int(m[2], 16), int(m[3], 16)) for m in map(RANGE.match, lines) if m]


def format_splits(header, units):
    """The file text, units in .text order."""
    def start(item):
        return next((a for sec, a, _ in ranges(item[1]) if sec == ".text"), 0)

    blocks = ["\n".join([name + ":", *lines]) for name, lines in sorted(units.items(), key=start)]
    return "\n\n".join([header, *blocks]) + "\n"


def auto_block(start, end):
    return f"auto/tu_{start:06x}.cpp", [f"\t.text       start:0x{start:08X} end:0x{end:08X}"]


def _pure_auto(name, lines):
    return name.startswith("auto/") and [r[0] for r in ranges(lines or [])] == [".text"]


def _covered(units):
    """Merged .text intervals."""
    out = []
    for a, b in sorted((a, b) for l in units.values() for sec, a, b in ranges(l) if sec == ".text"):
        if out and a <= out[-1][1]:
            out[-1][1] = max(out[-1][1], b)
        else:
            out.append([a, b])
    return out


def merge_splits(base, ours, theirs):
    """Three-way merge of a splits file by unit block, or None."""
    parsed = [parse_splits(t) for t in (base, ours, theirs)]
    if None in parsed:
        return None
    (bh, b), (oh, o), (th, t) = parsed
    if oh != th and bh not in (oh, th):
        return None
    merged = {}
    for name in {**b, **o, **t}:
        versions = [u.get(name) for u in (b, o, t)]
        if all(v is None or _pure_auto(name, v) for v in versions):
            continue  # auto/ units are what nobody has carved out: below
        was, mine, other = versions
        if mine != other and was not in (mine, other):
            return None
        keep = other if mine == was else mine
        if keep is not None:
            merged[name] = keep
    left = [[ranges(l)[0][1:] for n, l in u.items() if _pure_auto(n, l)] for u in (o, t)]
    for a, z in left[0]:
        for c, d in left[1]:
            if max(a, c) < min(z, d):
                new = auto_block(max(a, c), min(z, d))
                # a unit that already has exactly this range keeps its name: configure.py lists it
                name, lines = next(((n, l) for u in (o, t) for n, l in u.items()
                                    if _pure_auto(n, l) and ranges(l) == ranges(new[1])), new)
                if name in merged:
                    return None
                merged[name] = lines
    used = sorted(r for l in merged.values() for r in ranges(l))
    if any(x[0] == y[0] and y[1] < x[2] for x, y in zip(used, used[1:])):
        return None  # two units claim the same bytes
    have = _covered(merged)
    if not all(any(a <= c and d <= z for a, z in have) for c, d in _covered(b)):
        return None  # bytes that belonged to a unit fell through
    return format_splits(oh if oh != bh else th, merged)


def resolve(repo):
    """Resolve the conflicted merge in `repo`; True if it was committed."""
    files = _git(repo, "diff", "--name-only", "--diff-filter=U").stdout.split()
    if not files or not all(FILES.match(f) for f in files):
        return False
    fixed = {}
    for f in files:
        text = (repo / f).read_text()
        new = resolve_text(text)
        if new is None and SPLITS.match(f):
            new = merge_splits(*(_git(repo, "show", f":{stage}:{f}").stdout for stage in (1, 2, 3)))
        if new is None or "<<<<<<< " in new:
            return False
        fixed[f] = new
    for f, new in fixed.items():
        (repo / f).write_text(new)
    if _git(repo, "add", *fixed).returncode:
        return False
    return _git(repo, "commit", "-q", "--no-edit").returncode == 0
