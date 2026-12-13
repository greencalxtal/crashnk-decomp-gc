#!/usr/bin/env python3
"""Build with every Equivalent unit from source, run it, and bisect a failure.

One round of the fix loop (tools/runtest/README.md):

    tools/runtest/hunt.py --out /var/tmp/cnk-rv/hunt1

1. configure.py --non-matching (minus --equiv-retail, if given) + fastlink.py;
2. run.py on the result (copied to <out>/build, so the worktree can change);
3. on a failing verdict, unit_bisect.py --from-run on the run, which prints
   the culprit unit(s) and writes <out>/bisect/culprit.txt.

A passing run prints the Equivalent units it entered (<out>/run/result.json).
The worktree is left configured --non-matching.
"""

import signal
import argparse
import json
import shutil
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
REPO = HERE.parent.parent


def main():
    # A SIGTERM/SIGHUP unwinds like an exception, so the finally blocks stop
    # Dolphin and Xvfb (subprocess.run kills its child on the way out).
    for sig in (signal.SIGTERM, signal.SIGHUP):
        signal.signal(sig, lambda n, f: sys.exit(128 + n))
    ap = argparse.ArgumentParser(description=__doc__,
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--out", required=True)
    ap.add_argument("--equiv-retail", default=None,
                    help="units kept on their retail object (known bad, not fixed yet)")
    ap.add_argument("--goal", default="race")
    ap.add_argument("--race-secs", type=float, default=60.0)
    ap.add_argument("--bisect-goal", default=None,
                    help="goal of the bisection runs (default: the last milestone "
                    "the failing run reached, or main_menu)")
    ap.add_argument("--no-bisect", action="store_true")
    args = ap.parse_args()
    out = Path(args.out).resolve()
    out.mkdir(parents=True, exist_ok=True)

    cfg = [sys.executable, "configure.py", "--non-matching"]
    if args.equiv_retail:
        cfg += ["--equiv-retail", str(Path(args.equiv_retail).resolve())]
    subprocess.run(cfg, cwd=REPO, check=True, stdout=subprocess.DEVNULL)
    subprocess.run([sys.executable, str(HERE / "fastlink.py")], cwd=REPO, check=True)
    build = out / "build"
    if build.exists():
        shutil.rmtree(build)
    (build / "main_rel").mkdir(parents=True)
    fl = REPO / "build" / "GCNE7D" / "fastlink"
    for name in ("main.dol", "main.elf", "main_rel/main_rel.plf", "main_rel/main_rel.rel"):
        shutil.copyfile(fl / name, build / name)
    run = [sys.executable, str(HERE / "run.py"), "--build", str(build), "--out",
           str(out / "run"), "--clean", "--shots", "--goal", args.goal,
           "--race-secs", str(args.race_secs)]
    if args.equiv_retail:
        run += ["--equiv-retail", args.equiv_retail]
    subprocess.run(run)
    res = json.loads((out / "run" / "result.json").read_text())
    print("hunt: %s %s" % (res["verdict"], res["milestones"]))
    if res["verdict"] == "pass":
        print("hunt: %d Equivalent units entered" % len(res.get("ours_entered_units", [])))
        return 0
    print("hunt: %s" % json.dumps(res["detail"])[:2000])
    if args.no_bisect:
        return 1
    goal = args.bisect_goal
    if goal is None:
        order = ["rel_linked", "booted", "main_menu", "track", "race"]
        reached = [m for m in order if m in res["milestones"]]
        nxt = order[min(len(reached), len(order) - 1)]
        goal = nxt if nxt != "race" else "race"
    bis = [sys.executable, "-u", str(HERE / "unit_bisect.py"), "--out", str(out / "bisect"),
           "--from-run", str(out / "run"), "--goal", goal,
           "--race-secs", str(args.race_secs), "--run-args", "--backend Null"]
    if args.equiv_retail:
        bis += ["--keep-retail", args.equiv_retail]
    return subprocess.run(bis).returncode


if __name__ == "__main__":
    sys.exit(main())
