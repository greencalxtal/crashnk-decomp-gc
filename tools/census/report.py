#!/usr/bin/env python3
"""Turn census records (samples.jsonl) into a Markdown execution report.

Classes:
  hot    entered in at least --hot-share of the frame windows considered
         (windows after --hot-from / before --hot-to seconds), i.e. runs
         every frame of the part of the session that was measured;
  cold   entered at least once (entry breakpoint or PC sample), not hot;
  never  never entered in this session.

Usage: tools/census/report.py <out dir> [--hot-from S] [--hot-to S]
"""

import argparse
import json
import sys
import time
from collections import defaultdict
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

from symbols import AddressSpace  # noqa: E402

CLASSES = ("hot", "cold", "never")
DECOMPILED = ("matched", "equivalent", "matching-for")


def load_records(path):
    rec = {"samples": defaultdict(int), "coverage": set(), "rounds": [],
           "rel_base": None, "start": None, "end": None, "last_t": 0.0}
    for line in Path(path).read_text().splitlines():
        try:
            r = json.loads(line)
        except json.JSONDecodeError:
            continue  # a run killed mid-write leaves a partial last line
        kind = r.get("kind")
        rec["last_t"] = max(rec["last_t"], r.get("t", 0.0))
        pc = int(r["pc"], 16) if "pc" in r else None
        if kind == "sample":
            rec["samples"][pc] += 1
        elif kind == "coverage":
            rec["coverage"].add(pc)
        elif kind == "round":
            r["hits"] = {int(h, 16) for h in r["hits"]}
            rec["rounds"].append(r)
        elif kind == "rel_base":
            rec["rel_base"] = int(r["base"], 16)
        elif kind in ("start", "end"):
            rec[kind] = r
    return rec


def table(rows, header):
    out = ["| " + " | ".join(header) + " |",
           "|" + "|".join("---" for _ in header) + "|"]
    for row in rows:
        out.append("| " + " | ".join(str(c) for c in row) + " |")
    return "\n".join(out)


def kb(n):
    return "%.1f" % (n / 1024.0)


def pct(a, b):
    return "%.1f%%" % (100.0 * a / b) if b else "-"


def classify(space, rec, hot_from=0.0, hot_to=None, hot_share=0.9):
    """Return (funcs by address, class by address, per-function samples,
    per-function window count, windows considered)."""
    funcs = {f.addr: f for f in space.funcs if f.size}
    samples = defaultdict(int)
    unknown = 0
    for pc, n in rec["samples"].items():
        fn = space.function_at(pc)
        if fn is not None and fn.size:
            samples[fn.addr] += n
        else:
            unknown += n
    entered = set(samples) | {pc for pc in rec["coverage"] if pc in funcs}
    windows = [r for r in rec["rounds"] if r.get("ok")
               and r["t"] >= hot_from and (hot_to is None or r["t"] <= hot_to)]
    in_windows = defaultdict(int)
    for r in windows:
        for h in r["hits"]:
            in_windows[h] += 1
            if h in funcs:
                entered.add(h)
    need = max(1, hot_share * len(windows))
    cls = {}
    for a in funcs:
        if a not in entered:
            cls[a] = "never"
        elif windows and in_windows[a] >= need:
            cls[a] = "hot"
        else:
            cls[a] = "cold"
    return funcs, cls, samples, in_windows, windows, unknown


def group_of(space, f):
    """REL: subsystem from docs/SUBSYSTEMS.md; DOL: top folder of the unit."""
    if f.module == "rel":
        return "rel: " + (space.subsystem_at(f.addr) or "(unmapped)")
    unit = space.unit_at(f.addr) or ""
    return "dol: " + (unit.split("/")[0] if unit else "(no unit)")


def class_rows(items, key, space, cls):
    """Rows of functions/bytes per class, grouped by key(f)."""
    acc = defaultdict(lambda: {c: [0, 0] for c in CLASSES})
    for f in items:
        a = acc[key(f)][cls[f.addr]]
        a[0] += 1
        a[1] += f.size
    rows = []
    for k, v in acc.items():
        total = sum(x[1] for x in v.values())
        rows.append((k, total, v))
    return rows


def fmt_class_table(rows, label, sort_key=None):
    rows = sorted(rows, key=sort_key or (lambda r: r[0]))
    out = []
    for name, total, v in rows:
        out.append((name, kb(total),
                    "%s (%d)" % (kb(v["hot"][1]), v["hot"][0]),
                    "%s (%d)" % (kb(v["cold"][1]), v["cold"][0]),
                    "%s (%d)" % (kb(v["never"][1]), v["never"][0]),
                    pct(v["hot"][1] + v["cold"][1], total)))
    return table(out, (label, "KB", "hot KB (fns)", "cold KB (fns)",
                       "never KB (fns)", "run"))


def build_report(out_dir, space, hot_from=0.0, hot_to=None, hot_share=0.9):
    out_dir = Path(out_dir)
    rec = load_records(out_dir / "samples.jsonl")
    if rec["rel_base"] and not space.rel_base:
        space.set_rel_base(rec["rel_base"])
    funcs, cls, samples, in_win, windows, unknown = classify(
        space, rec, hot_from, hot_to, hot_share)
    total_samples = sum(rec["samples"].values())
    start = rec["start"] or {}
    all_f = list(funcs.values())

    L = []
    L.append("# Execution census - Crash Nitro Kart (GCNE7D)")
    L.append("")
    L.append("Generated %s by `tools/census/report.py` from `%s`." % (
        time.strftime("%Y-%m-%d %H:%M"), out_dir / "samples.jsonl"))
    L.append("")
    L.append("## Run")
    L.append("")
    L.append(table([
        ("mode", start.get("mode", "?")),
        ("length", "%.0f s" % rec["last_t"]),
        ("REL load address", "`0x%08x`" % rec["rel_base"] if rec["rel_base"] else "unknown"),
        ("PC samples", total_samples),
        ("functions entered (breakpoints)", len([a for a in rec["coverage"] if a in funcs])),
        ("frame windows", "%d complete, %d used (t >= %.0f s%s)" % (
            len([r for r in rec["rounds"] if r.get("ok")]), len(windows), hot_from,
            "" if hot_to is None else ", t <= %.0f s" % hot_to)),
        ("hot threshold", "entered in >= %.0f%% of the windows used" % (100 * hot_share)),
        ("samples outside any sized function", "%d (%s)" % (unknown, pct(unknown, total_samples))),
    ], ("", "")))
    L.append("")

    L.append("## Totals")
    L.append("")
    rows = class_rows(all_f, lambda f: {"dol": "main.dol", "rel": "main.rel"}[f.module],
                      space, cls)
    acc = {c: [0, 0] for c in CLASSES}
    for _n, _t, v in rows:
        for c in CLASSES:
            acc[c][0] += v[c][0]
            acc[c][1] += v[c][1]
    rows.append(("**all**", sum(x[1] for x in acc.values()), acc))
    L.append(fmt_class_table(rows, "module"))
    L.append("")

    L.append("## By subsystem")
    L.append("")
    L.append("REL rows follow `docs/SUBSYSTEMS.md` (in address order); DOL rows")
    L.append("group units by their top folder.")
    L.append("")
    rows = class_rows(all_f, lambda f: group_of(space, f), space, cls)
    order = {("rel: " + s.name): i for i, s in enumerate(space.subsystems)}
    L.append(fmt_class_table(rows, "subsystem",
                             sort_key=lambda r: (r[0].startswith("rel"),
                                                 order.get(r[0], 999), r[0])))
    L.append("")

    L.append("## By decomp state")
    L.append("")
    rows = class_rows(all_f, lambda f: space.decomp_state(space.unit_at(f.addr)),
                      space, cls)
    L.append(fmt_class_table(rows, "state", sort_key=lambda r: -r[1]))
    L.append("")
    L.append("States come from `configure.py` (`Matching` / `Equivalent` /")
    L.append("`MatchingFor` / `NonMatching`); a unit not listed there is `not-decompiled`.")
    L.append("")

    todo = [f for f in all_f if cls[f.addr] == "hot"
            and space.decomp_state(space.unit_at(f.addr)) not in DECOMPILED]
    todo.sort(key=lambda f: -f.size)
    L.append("## Hot functions not yet decompiled")
    L.append("")
    L.append("%d functions, %s KB, largest first." % (len(todo), kb(sum(f.size for f in todo))))
    L.append("")
    L.append(table([(f.name, "0x%x" % f.size, "%d/%d" % (in_win[f.addr], len(windows)),
                     pct(samples.get(f.addr, 0), total_samples),
                     group_of(space, f), space.unit_at(f.addr) or "-")
                    for f in todo],
                   ("function", "size", "windows", "CPU", "subsystem", "unit")))
    L.append("")

    L.append("## Top 40 functions by CPU time (PC samples)")
    L.append("")
    top = sorted((f for f in all_f if samples.get(f.addr)), key=lambda f: -samples[f.addr])[:40]
    L.append(table([(f.name, "0x%x" % f.size, samples[f.addr],
                     pct(samples[f.addr], total_samples), cls[f.addr],
                     group_of(space, f),
                     space.decomp_state(space.unit_at(f.addr))) for f in top],
                   ("function", "size", "samples", "CPU", "class", "subsystem", "state")))
    L.append("")

    if rec["rounds"]:
        L.append("## Frame windows")
        L.append("")
        L.append("Time, functions armed, functions entered within one frame.")
        L.append("")
        L.append(table([("%.0f" % r["t"], r["armed"], len(r["hits"]),
                         "yes" if r.get("ok") else "no (timeout)")
                        for r in rec["rounds"]],
                       ("t (s)", "armed", "entered", "complete")))
        L.append("")

    (out_dir / "report.md").write_text("\n".join(L) + "\n")
    tsv = ["addr (rel: .text offset)\tsize\tclass\twindows\tsamples\tmodule\tsubsystem\tunit\tstate\tname"]
    for f in sorted(all_f, key=lambda f: f.addr):
        unit = space.unit_at(f.addr)
        tsv.append("%08x\t%d\t%s\t%d\t%d\t%s\t%s\t%s\t%s\t%s" % (
            f.addr if f.module == "dol" else f.addr - space.rel_text_start,
            f.size, cls[f.addr], in_win[f.addr], samples.get(f.addr, 0),
            f.module, group_of(space, f)[5:], unit or "-",
            space.decomp_state(unit), f.name))
    (out_dir / "functions.tsv").write_text("\n".join(tsv) + "\n")
    print("census: report written to %s (and functions.tsv)" % (out_dir / "report.md"))


def main():
    ap = argparse.ArgumentParser(description=__doc__,
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("out", help="census output directory (holds samples.jsonl)")
    ap.add_argument("--repo", default=str(Path(__file__).resolve().parents[2]))
    ap.add_argument("--hot-from", type=float, default=0.0,
                    help="ignore frame windows before this many seconds")
    ap.add_argument("--hot-to", type=float, default=None)
    ap.add_argument("--hot-share", type=float, default=0.9)
    args = ap.parse_args()
    build_report(args.out, AddressSpace(args.repo), args.hot_from, args.hot_to,
                 args.hot_share)


if __name__ == "__main__":
    main()
