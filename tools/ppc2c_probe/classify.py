#!/usr/bin/env python3
"""How much of CNK can crashwoc-vita's ppc2c translate without DWARF?

    python3 configure.py && ninja
    python3 tools/ppc2c_probe/classify.py

Runs the translator over every function that has no C yet and counts what the
output would need to be correct on a little-endian host. ppc2c is read from
$CRASHWOC_VITA (default ~/projects/crashwoc-vita); nothing of it is copied.
Results: docs/PPC2C_PROBE.md.
"""
import collections
import json
import os
import re
import sys
from pathlib import Path

CRASHWOC = Path(os.environ.get("CRASHWOC_VITA", Path.home() / "projects/crashwoc-vita"))
sys.path.insert(0, str(CRASHWOC / "port/tools"))
sys.dont_write_bytecode = True
import ppc2c  # noqa: E402

ROOT = str(Path(__file__).resolve().parents[2])


class Data:
    addr, size, section, scope, items = 0, 0, "", "global", []

    def __init__(self, name):
        self.name, self.file = name, ""


class Stub(ppc2c.Ctx):
    """symbol resolution without objects or DWARF"""

    def __init__(self, funcs):
        self.by_name = {f.name: f for f in funcs.values()}
        self.funcs = {(f.file, f.name): f for f in funcs.values()}
        self.ti = None
        self.errors, self.warns, self.prof_names = [], [], []
        self.recomp, self.recomp_set, self.need_wrapper = [], set(), set()
        self.externs, self.native_calls, self.widths = {}, set(), collections.defaultdict(set)
        self.data, self.data_sorted, self.data_starts = [], [], []
        self.protos, self.narrow_fixes = {}, 0

    def find(self, file, name):
        f = self.by_name.get(name)
        return ("func", f) if f is not None else ("data", Data(name))

    def is_c_func(self, name):
        return False

    def allowed(self, f):
        return True

    def sym_addr(self, file, name):
        return "((u32)(uintptr_t)sym_%s)" % re.sub(r"\W", "_", name)

    def scalar_at(self, *a):
        return None

    def narrow(self, file, name, add, width):
        return add

    def ro_const(self, *a):
        return None


SAVE = re.compile(r"^f(1[4-9]|2\d|3[01]), [^,]*\(r1\),")
_ins = ppc2c.FnTr.ins
skipped = collections.Counter()


def ins(self, addr, mn, ops):
    # callee-saved paired-single spill/reload: translated registers are locals
    if mn in ("psq_l", "psq_st") and SAVE.match(ops):
        skipped["psq"] += 1
        return
    # CodeWarrior prologue/epilogue helpers, same reason
    if mn == "bl" and re.match(r"^_(save|rest)(gpr|fpr)_\d+$", ops):
        skipped["helper"] += 1
        return
    return _ins(self, addr, mn, ops)


ppc2c.FnTr.ins = ins


def load(asm):
    """name -> Func over a directory tree; the newest file wins (stale asm)"""
    funcs, age = {}, {}
    for d, _, files in os.walk(asm):
        _, glob, by_file = ppc2c.parse_funcs(d)
        for file, fs in by_file.items():
            m = os.path.getmtime(os.path.join(d, file))
            for name, f in fs.items():
                if name not in funcs or m > age[name]:
                    funcs[name], age[name] = f, m
    return funcs


NARROW = re.compile(r"^(lbz|lhz|lha|stb|sth)(u?x?)$")


def hazards(f):
    h = collections.Counter()
    for _, mn, ops in f.insns:
        base = mn.rstrip(".")
        if NARROW.match(base):
            if "(r1)" in ops:
                h["stack"] += 1
            elif "@" in ops:
                h["global"] += 1
            else:
                h["pointer"] += 1
        elif base == "rlwimi":
            h["rlwimi"] += 1
        elif (base.startswith("psq") and not SAVE.match(ops)) or base.startswith("ps_"):
            h["paired"] += 1
    return h


def main():
    report = json.load(open(os.path.join(ROOT, "build/GCNE7D/report.json")))
    status = {}
    for u in report["units"]:
        md = u.get("metadata", {})
        mod = md.get("module_name")
        for fn in u.get("functions", []):
            status[(mod, fn["name"])] = (not md.get("source_path"), int(fn.get("size", 0)),
                                         md.get("progress_categories", []))

    dol_funcs = load(os.path.join(ROOT, "build/GCNE7D/asm"))
    out = {}
    for mod, key, asm in (("DOL", "main", "build/GCNE7D/asm"), ("REL", "main_rel", "build/GCNE7D/main_rel/asm")):
        funcs = load(os.path.join(ROOT, asm))
        cx = Stub(funcs)
        for n, f in dol_funcs.items():
            cx.by_name.setdefault(n, f)  # REL code calls into the DOL
        rows = []
        for name, f in sorted(funcs.items()):
            st = status.get((key, name))
            if st is None or not f.insns:
                continue
            auto, size, _ = st
            if not auto:
                continue  # already has C
            h = hazards(f)
            before = len(cx.errors)
            try:
                code = ppc2c.FnTr(cx, f).translate()
                err = cx.errors[before:]
            except Exception as ex:  # a crash of the translator counts as a failure
                code, err = "", ["%s @%08X: crash %s: %s" % (name, f.addr, type(ex).__name__, ex)]
            rows.append({"name": name, "file": f.file, "size": len(f.insns) * 4, "errors": err,
                         "hazards": h, "lines": code.count("\n")})
        out[mod] = rows
        n, b = len(rows), sum(r["size"] for r in rows)
        print("%s: %d functions without C, %d B" % (mod, n, b))

        def show(label, pred):
            s = [r for r in rows if pred(r)]
            sb = sum(r["size"] for r in s)
            print("  %-52s %6d fn %5.1f%%  %9d B %5.1f%%" % (label, len(s), 100.0 * len(s) / n, sb, 100.0 * sb / b))

        show("translated with no error", lambda r: not r["errors"])
        ok = lambda r: not r["errors"]
        show("  and no 8/16-bit access outside the stack, no rlwimi",
             lambda r: ok(r) and not (r["hazards"]["pointer"] or r["hazards"]["global"] or r["hazards"]["rlwimi"]))
        show("  needs types: 8/16-bit access through a pointer", lambda r: ok(r) and r["hazards"]["pointer"])
        show("  needs data layout: 8/16-bit access to a global", lambda r: ok(r) and r["hazards"]["global"])
        show("  has rlwimi (possible bitfield)", lambda r: ok(r) and r["hazards"]["rlwimi"])
        show("fails: real paired-single code", lambda r: r["hazards"]["paired"] and r["errors"])
        show("fails: other reasons", lambda r: r["errors"] and not r["hazards"]["paired"])
        why = collections.Counter()
        for r in rows:
            if r["hazards"]["paired"]:
                continue
            for e in r["errors"]:
                m = re.sub(r"^.*?@[0-9A-F]{8}: ", "", e)
                why[re.sub(r" from .*", "", m.split(",")[0])[:60]] += 1
        for k, v in why.most_common(12):
            print("    err %5d  %s" % (v, k))


if __name__ == "__main__":
    main()
