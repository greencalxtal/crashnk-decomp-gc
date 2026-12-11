#!/usr/bin/env python3
"""Turn census records (samples.jsonl) into a Markdown execution report.

Classes:
  hot    entered in at least --hot-share of the frame windows considered
         (by default the windows taken during the race of an --auto run,
         otherwise all of them; --hot-from / --hot-to select by time),
         i.e. runs every frame of the part of the session that was measured;
  cold   entered at least once (entry breakpoint or PC sample), not hot;
  never  never entered in any of the runs.

Several runs (for instance an --auto run and a --play session) can be
merged: a function counts as entered if any run entered it.

Usage: tools/census/report.py <out dir> [<out dir> ...] [--into DIR]
                              [--hot-from S] [--hot-to S] [--hot-share F]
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
           "rel_base": None, "start": None, "end": None, "last_t": 0.0,
           "race_t": None, "path": str(path)}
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
        elif kind == "race":
            rec["race_t"] = r["t"]
    return rec


REL_SPAN = 0x400000   # main.rel with its bss is about 3.3 MB


def merge_records(recs):
    """Merge runs into one record.  REL addresses are moved to the load
    address of the first run that has one (OSLink places the REL at the
    same address in every boot, so this is normally a no-op)."""
    base0 = next((r["rel_base"] for r in recs if r["rel_base"]), None)

    def move(pc, base):
        if base and base0 and base != base0 and base <= pc < base + REL_SPAN:
            return pc - base + base0
        return pc

    out = {"samples": defaultdict(int), "coverage": set(), "rounds": [],
           "rel_base": base0, "runs": recs}
    for r in recs:
        b = r["rel_base"]
        for pc, n in r["samples"].items():
            out["samples"][move(pc, b)] += n
        out["coverage"] |= {move(pc, b) for pc in r["coverage"]}
        for w in r["rounds"]:
            out["rounds"].append(dict(w, hits={move(h, b) for h in w["hits"]},
                                      run=r))
    return out


def window_used(w, hot_from, hot_to):
    """Default (hot_from None): the race part of an --auto run, every window
    of other runs."""
    if not w.get("ok"):
        return False
    if hot_from is None:
        race_t = w["run"]["race_t"]
        lo = race_t if race_t is not None else 0.0
    else:
        lo = hot_from
    return w["t"] >= lo and (hot_to is None or w["t"] <= hot_to)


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


def classify(space, rec, hot_from=None, hot_to=None, hot_share=0.9):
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
    windows = [w for w in rec["rounds"] if window_used(w, hot_from, hot_to)]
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


def build_report(run_dirs, space, hot_from=None, hot_to=None, hot_share=0.9,
                 into=None):
    if isinstance(run_dirs, (str, Path)):
        run_dirs = [run_dirs]
    run_dirs = [Path(d) for d in run_dirs]
    out_dir = Path(into) if into else run_dirs[0]
    out_dir.mkdir(parents=True, exist_ok=True)
    runs = [load_records(d / "samples.jsonl") for d in run_dirs]
    rec = merge_records(runs)
    if rec["rel_base"] and not space.rel_base:
        space.set_rel_base(rec["rel_base"])
    funcs, cls, samples, in_win, windows, unknown = classify(
        space, rec, hot_from, hot_to, hot_share)
    total_samples = sum(rec["samples"].values())
    all_f = list(funcs.values())
    if hot_from is None:
        used = "the race of --auto runs, all windows of other runs"
    else:
        used = "t >= %.0f s%s" % (hot_from, "" if hot_to is None else ", t <= %.0f s" % hot_to)

    L = []
    L.append("# Execution census - Crash Nitro Kart (GCNE7D)")
    L.append("")
    L.append("Generated %s by `tools/census/report.py`." % time.strftime("%Y-%m-%d %H:%M"))
    L.append("")
    L.append("## Runs")
    L.append("")
    run_rows = []
    for r in runs:
        st = r["start"] or {}
        run_rows.append((
            "`%s`" % r["path"], st.get("mode", "?"), st.get("backend", "?"),
            "%.0f" % r["last_t"],
            "-" if r["race_t"] is None else "%.0f" % r["race_t"],
            "`0x%08x`" % r["rel_base"] if r["rel_base"] else "unknown",
            sum(r["samples"].values()),
            len([a for a in r["coverage"] if a in funcs]),
            "%d/%d" % (len([w for w in r["rounds"] if w.get("ok")]), len(r["rounds"]))))
    L.append(table(run_rows, ("samples.jsonl", "mode", "video", "length (s)", "race from (s)",
                              "REL base", "PC samples", "entered (breakpoints)",
                              "frame windows ok/all")))
    L.append("")
    L.append(table([
        ("functions entered, all runs", len([a for a in funcs if cls[a] != "never"])),
        ("frame windows used for hot", "%d (%s)" % (len(windows), used)),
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
        L.append("Run, time, functions armed, functions entered within one frame.")
        L.append("")
        L.append(table([(runs.index(r["run"]) + 1, "%.0f" % r["t"], r["armed"], len(r["hits"]),
                         ("yes" if window_used(r, hot_from, hot_to) else "no")
                         if r.get("ok") else "no (timeout)")
                        for r in rec["rounds"]],
                       ("run", "t (s)", "armed", "entered", "used for hot")))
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
    ap.add_argument("out", nargs="+", help="census output directories (hold samples.jsonl)")
    ap.add_argument("--into", default=None,
                    help="where report.md and functions.tsv go (default: the first run)")
    ap.add_argument("--repo", default=str(Path(__file__).resolve().parents[2]))
    ap.add_argument("--hot-from", type=float, default=None,
                    help="use frame windows from this many seconds on (all runs)")
    ap.add_argument("--hot-to", type=float, default=None)
    ap.add_argument("--hot-share", type=float, default=0.9)
    args = ap.parse_args()
    build_report(args.out, AddressSpace(args.repo), args.hot_from, args.hot_to,
                 args.hot_share, args.into)


if __name__ == "__main__":
    main()
