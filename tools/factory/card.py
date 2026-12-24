"""Task cards: everything a worker needs, built without spending tokens."""
import functools
import re
from collections import Counter, defaultdict

from common import BRIEF, MAIN_CHECKOUT, sh
from workqueue import pending_functions, symbols

LIB_HINTS = {
    "qhull": "qhull is public source: transfer it (docs/REFERENCES.md), do not decompile from scratch.",
    "Havok": "Havok has no public source; name classes from vtables/strings, keep the physics behaviour exact.",
    "(no unit)": "DOL code with no unit yet: carve it first (splits.txt). If it is Dolphin SDK or MSL, use docs/SDK_TRANSFER.md / docs/MSL_TRANSFER.md.",
}


def equivalent_notes(funcs, limit=12):
    """Existing EQUIVALENT.md rows of neighbouring units (style and pitfalls), grep only."""
    units = sorted({f["unit"] for f in funcs if f.get("unit")})
    lines = []
    for u in units[:4]:
        base = re.escape(u.split("/")[-1])
        code, out = sh(["grep", "-m", "4", "-E", base, "docs/EQUIVALENT.md"], cwd=MAIN_CHECKOUT)
        lines += out.splitlines()
    return lines[:limit]


def retail_asm(funcs, limit=60000):
    """(asm of the functions without address columns, functions that did not fit, their .s files)."""
    names = [f["name"] for f in funcs]
    root = MAIN_CHECKOUT / "build/GCNE7D"
    dirs = [str(d) for d in (root / "asm", root / "main_rel/asm") if d.is_dir()]
    _, out = sh(["grep", "-rlF", *(a for n in names for a in ("-e", f".fn {n},")), *dirs]) if dirs else (1, "")
    bodies, where = {}, {}
    for path in out.splitlines():
        with open(path, errors="replace") as f:
            for name, body in re.findall(r"^\.fn ([^,\n]+),[^\n]*\n(.*?)^\.endfn", f.read(), re.S | re.M):
                if name in names:
                    bodies[name] = re.sub(r"^/\*.*?\*/\s*", "", body, flags=re.M)
                    where[name] = path
    text, left, used = [], [], 0
    for n in names:
        if n in bodies and used + len(bodies[n]) <= limit:
            used += len(bodies[n])
            text.append(f"{n}:\n{bodies[n]}")
        else:
            left.append(n)
    return "\n".join(text), left, sorted({where[n] for n in left if n in where})


def declarations(asm, funcs):
    """The most used declaration in src/ and include/ of each function the asm calls."""
    called = sorted(set(re.findall(r"^\s*bl (\w+)", asm, re.M)) - {f["name"] for f in funcs})
    called = [c for c in called if not re.match(r"_(save|rest)[gf]pr_", c)]
    if not called:
        return []
    _, out = sh(["git", "grep", "-hwF", *(a for c in called for a in ("-e", c)), "--", "src", "include"], cwd=MAIN_CHECKOUT)
    seen = {}
    for line in out.splitlines():
        line = line.strip()
        m = re.match(r"(?:extern\b[^;=]*?|[A-Za-z_][\w \t*&:]*?)[\s*&](\w+)\([^;{]*\)\s*;", line)
        if m and m.group(1) in called and not re.match(r"(return|else|goto)\b", line):
            seen.setdefault(m.group(1), Counter())[re.sub(r'^extern "C" ', "", m.group(0))] += 1
    return [seen[c].most_common(1)[0][0] for c in called if c in seen]


def shape(body):
    """(instructions with symbols and labels masked, the set of runs of 4 mnemonics)."""
    code = [re.sub(r"^/\*.*?\*/\s*", "", l).strip() for l in body.splitlines()]
    code = [l for l in code if l and not l.startswith(".")]
    names = [l.split()[0] for l in code]
    masked = tuple(re.sub(r"\.L_\w+|\b[A-Za-z_]\w{4,}(?:@\w+)?", "S", l) for l in code)
    return masked, frozenset(zip(names, names[1:], names[2:], names[3:]))


@functools.cache
def shapes():
    """({function: shape}, {solved function: unit}); about 5 s, once per `fac claim`."""
    state = {f["name"]: f for f in pending_functions()}
    root, out = MAIN_CHECKOUT / "build/GCNE7D", {}
    for d in ("asm", "main_rel/asm"):
        for path in (root / d).rglob("*.s"):
            for name, body in re.findall(r"^\.fn ([^,\n]+),[^\n]*\n(.*?)^\.endfn", path.read_text(errors="replace"), re.S | re.M):
                if name in state:
                    out.setdefault(name, shape(body))
    return out, {n: state[n]["unit"] for n in out if state[n]["unit"] and not state[n]["pending"]}


@functools.cache
def solved_index():
    known, solved = shapes()
    same, runs = {}, defaultdict(list)
    for n in solved:
        same.setdefault(known[n][0], n)
        for x in known[n][1]:
            runs[x].append(n)
    return same, runs


def closest(name):
    """(solved function most like `name`, similarity 0..1); 1 means the same instructions."""
    known, solved = shapes()
    if name not in known:
        return None, 0
    same, runs = solved_index()
    masked, mine = known[name]
    if masked in same:
        return same[masked], 1
    if len(mine) < 8:  # too short for the score to mean anything
        return None, 0
    hits = Counter()
    for x in mine:
        if len(runs[x]) < 3000:  # prologue runs that everything shares
            hits.update(runs[x])
    best = max(((k / (len(mine) + len(known[n][1]) - k), n) for n, k in hits.most_common(40)), default=(0, None))
    return best[1], min(best[0], 0.99)


def source_of(name, unit):
    """(path, C of `name`) in the source of `unit`, or None."""
    for path in (f"src/{unit}", f"src/rel/{unit}", f"build/GCNE7D/twins/{unit}"):
        path = MAIN_CHECKOUT / path
        if path.is_file():
            text = path.read_text(errors="replace")
            m = re.search(rf"^[^\n;]*\b{re.escape(name)}\s*\([^;{{]*\{{.*?^\}}", text, re.S | re.M)
            return (path.relative_to(MAIN_CHECKOUT), m[0]) if m else None
    return None


def similar(funcs, floor=0.75, limit=16000):
    """Card lines: the C of the solved function closest to each one, when it is close."""
    out, shown, used = [], set(), 0
    for f in funcs:
        twin, score = closest(f["name"])
        found = twin and score >= floor and source_of(twin, shapes()[1][twin])
        if not found:
            continue
        path, body = found
        how = "same instructions, other symbols" if score == 1 else f"{score:.0%} alike"
        out.append(f"- `{f['name']}`: {how} as `{twin}` ({path})")
        if twin not in shown and used + len(body) <= limit:
            shown.add(twin)
            used += len(body)
            out += ["```", body, "```"]
    return out


def render(job, minutes):
    if job.get("kind") == "task":
        return (f"# Tool task {job['id']}: {job.get('subsystem')}\n\n{job.get('text') or job.get('note') or ''}\n\n"
                f"Time budget: {minutes} minutes. Commit on your branch; the integrator merges it "
                f"if both retail hashes stay green. Finish with a short report.\n")
    funcs = job["funcs"]
    # the queue keys REL code by file offset; symbols_rel.txt and splits_rel.txt use .text-relative addresses
    off = 0 if job["module"] != "rel" else dict(
        (n, o) for n, o, _ in symbols.read_rel_header(MAIN_CHECKOUT / "orig/GCNE7D/sys/main.rel"))[".text"]
    rows = "\n".join(
        f"| `{f['name']}` | 0x{f['addr'] - off:X} | {f['size']} | {f['cls']} | {f['unit'] or '(none)'} |"
        for f in funcs)
    hints = [v for k, v in LIB_HINTS.items() if k in (job.get("subsystem") or "")]
    notes = equivalent_notes(funcs)
    kind = job.get("kind", "decomp")
    head = {
        "decomp": "Decompile these functions.",
        "fix": "Your branch was REJECTED by the integration gate. Fix the failure below on this branch (or revert the offending unit), keep the rest.",
        "conflict": "Your branch conflicts with main. Run `git merge origin/main`, resolve every conflict keeping both sides' work (splits/symbols/configure/EQUIVALENT keep both entries), build, commit the merge.",
    }[kind]
    card = [
        f"# Task card {job['id']} ({kind}, tier {job['tier_name']})",
        "",
        head,
        f"Module `{job['module']}`, range 0x{job['start'] - off:X}..0x{job['end'] - off:X}, "
        f"{job['bytes']} bytes, class {job['cls']}, subsystem: {job.get('subsystem') or '-'}.",
        f"Time budget: {minutes} minutes, then commit and stop.",
        "",
        "| Function | Address | Bytes | Census | Unit |",
        "|---|---|---|---|---|",
        rows,
    ]
    if hints:
        card += ["", "Hints:"] + [f"- {h}" for h in hints]
    if job.get("history"):
        card += ["", "Earlier attempts on this range (do not repeat them):"] + [f"- {h}" for h in job["history"]]
    if job.get("error"):
        card += ["", "Gate failure log (tail):", "```", job["error"][-3000:], "```"]
    if notes:
        card += ["", "Nearby EQUIVALENT.md rows (format and known pitfalls):"] + notes
    asm, left, files = retail_asm(funcs)
    decls = declarations(asm, funcs)
    if decls:
        card += ["", 'Callees already declared elsewhere (`extern "C"`; the most used form, check the arguments):',
                 "```", *decls, "```"]
    twins = similar(funcs)
    if twins:
        card += ["", "Already solved functions like yours: start from their C and change what the asm changes:", *twins]
    if asm:
        card += ["", "Retail asm:", "```", asm.rstrip(), "```"]
    if left:
        card += ["", f"Asm not included: {', '.join(left)}. Look in: {', '.join(files) or '(not found)'}"]
    return "\n".join(card) + "\n"


def brief():
    return (BRIEF / "worker.md").read_text()
