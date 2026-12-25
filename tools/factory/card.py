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
    addrs = {f["name"]: f["addr"] for f in funcs}
    root = MAIN_CHECKOUT / "build/GCNE7D"
    dirs = [str(d) for d in (root / "asm", root / "main_rel/asm") if d.is_dir()]
    _, out = sh(["grep", "-rlF", *(a for n in names for a in ("-e", f".fn {n},")), *dirs]) if dirs else (1, "")
    bodies, where = {}, {}
    for path in out.splitlines():
        with open(path, errors="replace") as f:
            for name, body in re.findall(r"^\.fn ([^,\n]+),[^\n]*\n(.*?)^\.endfn", f.read(), re.S | re.M):
                # names repeat (OnReset x3): the first line's address or file offset must be the function's
                start = re.match(r"/\* ([0-9A-F]+) ([0-9A-F]+) ", body)
                if name in names and (not start or addrs[name] in (int(start[1], 16), int(start[2], 16))):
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


def referenced(asm):
    """(called functions, data and other symbols) the asm names, compiler helpers left out."""
    called = set(re.findall(r"^\s*bl (\w+)", asm, re.M))
    other = set(re.findall(r'([A-Za-z_]\w*)(?:\+0x\w+)?@(?:ha|l|h|sda21)\b', asm)) - called
    return sorted(c for c in called if not re.match(r"_(save|rest)[gf]pr_", c)), sorted(
        o for o in other if not o.startswith("jumptable_"))


def declarations(names):
    """({name: its most used declaration in src/ and include/}, {name: a file that has it in another form})."""
    if not names:
        return {}, {}
    _, out = sh(["git", "grep", "-wF", *(a for n in names for a in ("-e", n)), "--", "src", "include"], cwd=MAIN_CHECKOUT)
    wanted, seen, where = set(names), {}, {}
    for hit in out.splitlines():
        path, _, line = hit.partition(":")
        line = re.sub(r'^extern "C" (?!\{)', "", line.strip())
        for n in wanted.intersection(re.findall(r"\w+", line)):
            where.setdefault(n, path)
        if re.match(r"(return|else|goto)\b", line):
            continue
        found = []
        m = re.match(r"((?:extern\b[^;=]*?|[A-Za-z_][\w \t*&:]*?)[\s*&](\w+)\([^;{]*\))\s*[;{]", line)
        if m:
            found = [(m[2], m[1] + ";")]
        elif re.fullmatch(r"[A-Za-z_][\w ]*[\s*]+\w+[^;=()]*;.*", line):
            first, *more = line.split(";")[0].split(",")
            m = re.match(r"(.*?)([*\s]*\b\w+(?:\[\w*\])*)$", first.strip().removeprefix("extern "))
            for d in [m[2], *more] if m else []:
                found.append((re.search(r"\w+", d)[0], f"extern {m[1]} {d.strip()};"))
        for n, text in found:
            if n in wanted:
                seen.setdefault(n, Counter())[text] += 1
    known = {n: seen[n].most_common(1)[0][0] for n in names if n in seen}
    return known, {n: f for n, f in where.items() if n not in known}


def data_facts(names):
    """{name: "section, size, first value"} from the symbol files and dtk's .s files."""
    if not names:
        return {}
    config = MAIN_CHECKOUT / "config/GCNE7D"
    wanted, out = set(names), {}
    for path in (config / "symbols.txt", config / "symbols_rel.txt"):
        for name, section, attrs in re.findall(r"^(\w+) = (\.\w+):\w+; // (.*)", path.read_text() if path.exists() else "", re.M):
            if name in wanted:
                size = re.search(r"size:(0x\w+)", attrs)
                out[name] = f"{section} {size[1] if size else '?'}"
    dirs = [str(d) for d in (MAIN_CHECKOUT / "build/GCNE7D/asm", MAIN_CHECKOUT / "build/GCNE7D/main_rel/asm") if d.is_dir()]
    _, text = sh(["grep", "-rhF", "-A1", *(a for n in names for a in ("-e", f".obj {n},")), *dirs]) if dirs else (1, "")
    for name, value in re.findall(r"^\.obj (\w+),.*\n\s+(\.(?:float|double|string|4byte|2byte|byte) .*)", text, re.M):
        if name in out and "," not in out[name]:
            out[name] += f", {value[:80]}"
    return out


def symbol_lines(asm, funcs):
    """What a worker would grep for: (declarations of its functions, their callees and data; symbols without one)."""
    called, other = referenced(asm)
    own = [f["name"] for f in funcs]
    names = list(dict.fromkeys(own + called + other))
    (known, elsewhere), facts = declarations(names), data_facts(other)
    notes = {n: "  // " + "; ".join(x for x in (facts.get(n), n in elsewhere and f"used in {elsewhere[n]}") if x)
             for n in names if n in facts or n in elsewhere}
    return ([known[n] + notes.get(n, "") for n in names if n in known],
            [n + notes.get(n, "") for n in names if n not in known and n not in own])


def add_command(funcs, module, off):
    """The `unit.py add` calls that carve the card: one unit per run of adjacent functions,
    in the folder of the closest unit below (REL: auto/, a carve stays inside one auto/ block)."""
    placed = []
    if module != "rel":
        text = (MAIN_CHECKOUT / "config/GCNE7D/splits.txt").read_text()
        placed = sorted((int(a, 16), u.split("/")[0]) for u, a in re.findall(
            r"^((?!main/)[^\s:]+/[^\s:]+):\n\s+\.text\s+start:(0x\w+)", text, re.M))
    runs = []
    for f in funcs:
        start, unit = f["addr"] - off, f["unit"]
        if runs and runs[-1][1] == start and runs[-1][2] == unit:
            runs[-1][1] = start + f["size"]
        else:
            runs.append([start, start + f["size"], unit])
    dirs = defaultdict(list)
    for start, end, _ in runs:
        folder = "auto" if module == "rel" else max((p for p in placed if p[0] <= start), default=(0, "ig"))[1]
        dirs[folder] += [f"0x{start:X}", f"0x{end:X}"]
    return [f"python3 tools/factory/unit.py add {d} {' '.join(r)}" for d, r in dirs.items()]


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
    funcs = pending_functions()
    repeated = {n for n, k in Counter(f["name"] for f in funcs).items() if k > 1}
    state = {f["name"]: f for f in funcs if f["name"] not in repeated}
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
    if kind == "decomp":
        card += ["", "Carve them (one unit per run of adjacent functions; split a run further if you like):",
                 "```", *add_command(funcs, job["module"], off), "```"]
    decls, new = symbol_lines(asm, funcs)
    if decls:
        card += ["", 'Already declared elsewhere (`extern "C"`; the most used form, check the arguments):',
                 "```", *decls, "```"]
    if new:
        card += ["", "No declaration in src/ or include/: write it yourself from the asm, do not search (a file is named where one uses it):",
                 "```", *new, "```"]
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
