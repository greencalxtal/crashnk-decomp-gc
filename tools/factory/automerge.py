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
"""
import re
import subprocess

FILES = re.compile(r"^(configure\.py|config/GCNE7D/(splits\w*|symbols\w*)\.txt)$")
ADDR = re.compile(r"(?:0x)?([0-9A-Fa-f]{5,8})")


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


def resolve(repo):
    """Resolve the conflicted merge in `repo`; True if it was committed."""
    files = _git(repo, "diff", "--name-only", "--diff-filter=U").stdout.split()
    if not files or not all(FILES.match(f) for f in files):
        return False
    fixed = {}
    for f in files:
        text = (repo / f).read_text()
        new = resolve_text(text)
        if new is None or "<<<<<<< " in new:
            return False
        fixed[f] = new
    for f, new in fixed.items():
        (repo / f).write_text(new)
    if _git(repo, "add", *fixed).returncode:
        return False
    return _git(repo, "commit", "-q", "--no-edit").returncode == 0
