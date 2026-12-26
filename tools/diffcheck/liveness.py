"""Argument and return registers of retail functions, from the dtk asm.

A backward liveness pass over each function's control flow (labels and
branches of the asm) gives the argument registers it reads before writing
(r3..r10, f1..f8). A float register above a gap (f3 without f1, f2) that no
direct caller loads for the call is no argument: the callee only stores it
uninitialised. Calls read the live-in set of their callee (worklist over
the call graph), indirect calls read r3 (a second, "strict" pass without that
guess is used where our source declares void / no parameters), a `bctr` (switch) goes to the targets of the jump table it loads (any label when
none is found).
At every `bl F` the registers live after the call tell whether some caller
uses F's r3, r4 or f1. Cached in build/diffcheck/liveness.json.
"""
import json
import os
import re
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
ASM = [ROOT / "build/GCNE7D/asm", ROOT / "build/GCNE7D/main_rel/asm"]
CACHE = ROOT / "build/diffcheck/liveness.json"

ARGS = sum(1 << r for r in range(3, 11)) | sum(1 << (32 + f) for f in range(1, 9))
VOLATILE = (1 | sum(1 << r for r in range(3, 13))) | sum(1 << (32 + f) for f in range(0, 14))
# a function reading all of r5..r10 and f1..f8 saves them for va_arg
VARIADIC = sum(1 << r for r in range(5, 11)) | sum(1 << (32 + f) for f in range(1, 9))
R3, R4, F1 = 1 << 3, 1 << 4, 1 << 33
SAVE_REST = re.compile(r"^_(save|rest)[gf]pr_\d+$")
ALL_GPR_FROM = {n: sum(1 << r for r in range(n, 32)) for n in range(32)}

FLOATS = sum(1 << (32 + f) for f in range(1, 9))
# jump table entries: `.rel fn, .L_x` or `.4byte fn+0x3C`, inside a data .obj
ENTRY = re.compile(r"^\s*\.(?:rel\s+([^\s,]+),\s*(\.L_\w+)|4byte\s+(\w+)\+0x([0-9A-F]+))\s*$")
REF = re.compile(r'("[^"]*"|[\w$.]+)@(?:ha|l)\b')
REG = re.compile(r"(?<![\w@.])([rf])(\d{1,2})(?![\w])")
LINE = re.compile(r"^/\* [0-9A-F]{8} [0-9A-F]{8}  (?:[0-9A-F]{2} ){4}\*/\s+(\S+)\s*(.*)$")
CONDS = ("eq", "ne", "lt", "gt", "le", "ge", "so", "ns", "un", "nu", "nl", "ng", "dnz", "dz", "dnzt", "dnzf", "dzt",
         "dzf", "t", "f", "c")


def mask(tok):
    m = 0
    for kind, n in REG.findall(tok):
        n = int(n)
        if n < 32:
            m |= 1 << (n if kind == "r" else 32 + n)
    return m


def classify(mn, ops):
    """-> (use, define, kind, target); kind: op call tail ret jump cjump cret switch icall"""
    base = mn.rstrip(".+-")
    toks = [t.strip() for t in ops.split(",")] if ops else []
    if base == "b":
        if toks and toks[0].startswith(".L_"):
            return 0, 0, "jump", toks[0]
        return 0, 0, "tail", toks[0] if toks else None
    if base == "bl":
        if toks and SAVE_REST.match(toks[0]):
            return 0, 0, "op", None  # register save/restore helpers: no arguments
        return 0, 0, "call", toks[0] if toks else None
    if base == "blr":
        return 0, 0, "ret", None
    if base in ("bctrl", "blrl"):
        return R3, 0, "icall", None
    if base == "bctr":
        return 0, 0, "switch", None
    if base.startswith("b") and len(base) > 1:
        rest = base[1:]
        if rest.endswith("lr") and rest[:-2] in CONDS:
            return 0, 0, "cret", None
        if rest.endswith("ctr") and rest[:-3] in CONDS:
            return 0, 0, "switch", None
        if rest.endswith("l") and rest[:-1] in CONDS:
            return 0, 0, "call", toks[-1] if toks else None
        if rest in CONDS:
            label = next((t for t in toks if t.startswith(".L_")), None)
            return 0, 0, "cjump", label
    regs = [mask(t) for t in toks]
    allm = 0
    for m in regs:
        allm |= m
    if base in ("stmw",):
        n = int(REG.findall(toks[0])[0][1])
        return ALL_GPR_FROM[n] | allm, 0, "op", None
    if base == "lmw":
        n = int(REG.findall(toks[0])[0][1])
        return allm & ~regs[0], ALL_GPR_FROM[n], "op", None
    if base.startswith("st") or base.startswith("psq_st"):
        d = 0
        if base.endswith("u") or base.endswith("ux"):
            d = mask(toks[-1].split("(")[-1]) if "(" in toks[-1] else (regs[1] if len(regs) > 1 else 0)
        return allm, d, "op", None
    if base.startswith(("cmp", "fcmp", "tw", "dcb", "icb", "mt", "sync", "isync", "eieio", "cr", "mcrf")):
        return allm, 0, "op", None
    if base in ("rlwimi", "inslwi", "insrwi"):
        return allm, regs[0], "op", None
    if not toks:
        return 0, 0, "op", None
    use = 0
    for m in regs[1:]:
        use |= m
    define = regs[0]
    if base.startswith("l") and (base.endswith("u") or base.endswith("ux")) and len(toks) > 1:
        define |= mask(toks[-1].split("(")[-1]) if "(" in toks[-1] else regs[1]
    return use, define, "op", None


def parse_file(path):
    """-> ({function: [(use, define, kind, target, label)]},
    {function: {jump table: set of labels or instruction indices}})"""
    funcs, cur, label = {}, None, None
    tables, obj, refs = {}, None, ()
    with open(path, errors="replace") as f:
        for line in f:
            if line.startswith(".fn "):
                cur = funcs.setdefault(line[4:].split(",")[0].strip(), [])
                label, refs = [], ()
                continue
            if line.startswith(".endfn"):
                cur = None
                continue
            if cur is None:
                if line.startswith(".obj "):
                    obj = line[5:].split(",")[0].strip()
                elif m := ENTRY.match(line):
                    target = m[2] or int(m[4], 16) // 4
                    tables.setdefault(m[1] or m[3], {}).setdefault(obj, set()).add(target)
                continue
            if line.startswith(".L_"):
                label.append(line.strip().rstrip(":"))
                continue
            m = LINE.match(line)
            if not m:
                continue
            use, define, kind, target = classify(m[1], m[2].split("#")[0].strip())
            if ref := REF.search(m[2]):
                refs = (ref[1], *refs)
            if kind == "switch":
                target = refs  # symbols loaded so far, latest first (resolve_switches)
            cur.append((use, define, kind, target, label))
            label = []
    return funcs, tables


def resolve_switches(funcs, tables):
    """give every `bctr` the targets of the jump table it loads, else None (any label)"""
    for name, insns in funcs.items():
        found = tables.get(name, {})
        for i, x in enumerate(insns):
            if x[2] == "switch":
                targets = next((found[r] for r in x[3] or () if r in found), None)
                insns[i] = (*x[:3], targets, x[4])


def analyse(insns, livein_of, icall_use=R3):
    """backward liveness; -> (live-in mask, {call index: live-after mask})"""
    n = len(insns)
    labels = {}
    for i, x in enumerate(insns):
        for lab in x[4]:
            labels[lab] = i
    all_labels = sorted(set(labels.values()))
    succ = []
    for i, (use, define, kind, target, _) in enumerate(insns):
        if kind in ("ret", "tail"):
            succ.append(())
        elif kind == "jump":
            succ.append((labels[target],) if target in labels else ())
        elif kind == "cjump":
            succ.append(tuple(s for s in (labels.get(target), i + 1) if s is not None and s < n))
        elif kind == "cret":
            succ.append((i + 1,) if i + 1 < n else ())
        elif kind == "switch":
            succ.append(tuple(all_labels) if target is None else
                        tuple({labels.get(t, t) for t in target} & set(range(n))))
        else:
            succ.append((i + 1,) if i + 1 < n else ())
    use_def = []
    for use, define, kind, target, _ in insns:
        if kind == "call":
            use_def.append((livein_of(target), VOLATILE))
        elif kind == "tail":
            use_def.append((livein_of(target), 0))
        elif kind == "icall":
            use_def.append((icall_use, VOLATILE))
        else:
            use_def.append((use, define))
    live = [0] * (n + 1)
    changed = True
    while changed:
        changed = False
        for i in range(n - 1, -1, -1):
            out = 0
            for s in succ[i]:
                out |= live[s]
            use, define = use_def[i]
            v = use | (out & ~define)
            if v != live[i]:
                live[i] = v
                changed = True
    after = {}
    for i, x in enumerate(insns):
        if x[2] == "call":
            out = 0
            for s in succ[i]:
                out |= live[s]
            after[i] = out
    return (live[0] if n else 0) & ARGS, after


def floats_set(insns, entry, livein_of):
    """-> {callee: float argument registers one of its calls here may pass: written
    (or in `entry`) and not read since, so not a leftover temporary}"""
    labels = {lab: i for i, x in enumerate(insns) for lab in x[4]}
    n = len(insns)
    before = [None] * n  # None: unreachable
    if n:
        before[0] = entry
    work = [0] if n else []
    found = {}
    while work:
        i = work.pop()
        use, define, kind, target, _ = insns[i]
        v = before[i]
        if kind in ("call", "tail"):
            found[target] = found.get(target, 0) | v
        if kind in ("call", "icall"):
            v = 1 << 33  # f1 may carry the result; the others are clobbered
        else:
            v = v & ~use | define & FLOATS
        if kind in ("ret", "tail"):
            succ = ()
        elif kind == "jump":
            succ = (labels.get(target),)
        elif kind == "cjump":
            succ = (labels.get(target), i + 1)
        elif kind == "switch":
            succ = labels.values() if target is None else [labels.get(t, t) for t in target]
        else:
            succ = (i + 1,)
        for s in succ:
            if s is not None and s < n and (before[s] is None or before[s] | v != before[s]):
                before[s] = v | (before[s] or 0)
                work.append(s)
    return found


def above_gap(m):
    """float registers of a live-in mask that follow an unread one (f1 first)"""
    bit = 1 << 33
    while m & bit:
        bit <<= 1
    return m & FLOATS & ~(bit - 1)


def solve(funcs, icall_use):
    """-> ({function: live-in}, {callee: return registers its callers read})"""
    livein = {name: 0 for name in funcs}
    callers = {name: set() for name in funcs}
    for name, insns in funcs.items():
        for x in insns:
            if x[2] in ("call", "tail") and x[3] in callers:
                callers[x[3]].add(name)

    keep = {}  # callee -> mask without the float registers no caller sets

    def livein_of(target):
        if target in livein:
            v = livein[target] & keep.get(target, -1)
            return R3 if v & VARIADIC == VARIADIC else v
        return ARGS  # unknown callee: every argument register

    def propagate():
        work = list(funcs)
        queued = set(work)
        while work:
            name = work.pop()
            queued.discard(name)
            v, _ = analyse(funcs[name], livein_of, icall_use)
            if v != livein[name]:
                livein[name] |= v
                for c in callers[name]:
                    if c not in queued:
                        queued.add(c)
                        work.append(c)

    propagate()
    # least fixpoint: an own argument counts as set only once a caller supplies it
    # (a function without direct callers: all of its own)
    supplied = {name: 0 for name in funcs if callers[name]}
    changed = True
    while changed:
        changed = False
        for name, insns in funcs.items():
            # without direct callers: its own floats up to the first gap, not a callee's leftover
            own = supplied.get(name, FLOATS & ~above_gap(livein[name]))
            entry = livein[name] & own & FLOATS
            for target, v in floats_set(insns, entry, livein_of).items():
                if target in supplied and v & ~supplied[target]:
                    supplied[target] |= v
                    changed = True
    # a variadic function keeps its va_arg saves: they are how it is recognised
    keep.update((name, ~(above_gap(livein[name]) & ~m)) for name, m in supplied.items()
                if livein[name] & VARIADIC != VARIADIC)
    for name in funcs:
        livein[name] = 0
    propagate()
    livein = {name: v & keep.get(name, -1) for name, v in livein.items()}
    used = {}
    for name, insns in funcs.items():
        _, after = analyse(insns, livein_of, icall_use)
        for i, out in after.items():
            t = insns[i][3]
            used[t] = used.get(t, 0) | (out & (R3 | R4 | F1))
    return livein, used


def build():
    files = [str(p) for d in ASM for p in sorted(d.rglob("*.s"))]
    funcs, tables = {}, {}
    with ProcessPoolExecutor(os.cpu_count()) as pool:
        for part in pool.map(parse_file, files, chunksize=16):
            funcs.update(part[0])
            for name, found in part[1].items():
                for obj, targets in found.items():
                    tables.setdefault(name, {}).setdefault(obj, set()).update(targets)
    resolve_switches(funcs, tables)
    livein, used = solve(funcs, R3)
    strict_args, strict_used = solve(funcs, 0)
    # registers each function writes itself (for functions without callers)
    writes = {}
    for name, insns in funcs.items():
        m = 0
        for use, define, kind, target, _ in insns:
            if kind in ("call", "tail", "icall"):
                m |= R3
            else:
                m |= define & (R3 | R4 | F1)
        writes[name] = m
    data = {"args": livein, "returns": used, "writes": writes,
            "strict_args": strict_args, "strict_returns": strict_used}
    CACHE.parent.mkdir(parents=True, exist_ok=True)
    CACHE.write_text(json.dumps(data))
    return data


class Liveness:
    def __init__(self, data):
        self._args = data["args"]
        self._ret = data["returns"]
        self._writes = data.get("writes", {})
        self._strict_args = data.get("strict_args", {})
        self._strict_ret = data.get("strict_returns", {})
        self.declared = {}
        self.noargs = set()

    def args(self, name):
        """(gpr numbers, fpr numbers) the callee reads; unknown -> r3 only"""
        m = self._args.get(name)
        if name in self.noargs:  # r3 passing into an indirect call is then a leftover
            m = self._strict_args.get(name, m)
        if m is None:
            return {3}, set()
        if m & VARIADIC == VARIADIC:
            return {3}, set()  # variadic: only the first argument is known
        return {r for r in range(3, 11) if m >> r & 1}, {f for f in range(1, 9) if m >> (32 + f) & 1}

    def out_mask(self, name):
        """bit i set: r3+i may be an out-pointer of the callee; all of
        r3..r10 when it is unknown or variadic"""
        m = self._args.get(name)
        if m is None or m & VARIADIC == VARIADIC:
            return 0xFF
        return m >> 3 & 0xFF

    def returns(self, name):
        """return registers worth comparing: those a retail caller reads,
        else the declared type in our source (set by run.py), else r3 and f1"""
        m = self._ret.get(name)
        # declared void: r3 merely passing into a caller's indirect call is no read;
        # a caller that reads it directly still counts
        # shortcut: a wrong void whose result is only passed on by `fp(f())` is missed
        if m is not None and self.declared.get(name) == ():
            m = self._strict_ret.get(name, m)
        if m is None and name in self.declared:
            return self.declared[name]
        if m is None:
            # no retail caller: the registers the function writes itself
            # (f1 set by a callee and returned unchanged is not compared)
            m = self._writes.get(name, R3 | F1) & (R3 | F1)
        return tuple(n for n, b in (("r3", R3), ("r4", R4), ("f1", F1)) if m & b)


def load():
    stamp = max((ROOT / "build/GCNE7D/main.elf").stat().st_mtime, Path(__file__).stat().st_mtime)
    if CACHE.exists() and CACHE.stat().st_mtime > stamp:
        data = json.loads(CACHE.read_text())
    else:
        data = build()
    return Liveness(data)
