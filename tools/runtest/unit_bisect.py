#!/usr/bin/env python3
"""Find which Equivalent unit(s) make the --non-matching build fail at runtime.

Every test builds main.dol + main.rel with a subset S of the Equivalent units
linked from our source and the rest from their retail objects
(`configure.py --non-matching --equiv-retail <file>`), boots it with
tools/runtest/run.py and calls it failing when the verdict is in --fail-on.
A delta-debugging search (ddmin with the two-halves interaction case) then
narrows the candidate set to a minimal failing subset, usually one unit.

    tools/runtest/unit_bisect.py --out /var/tmp/cnk-rv/bisect1 --from-run /var/tmp/cnk-rv/runs/all

Candidates: --units FILE (one unit per line), or the Equivalent units entered
by a failing run (--from-run DIR, its result.json) with --all as a fallback
search over every Equivalent unit.  --goal stops each run at a milestone
(boot faults are found faster with --goal main_menu).

Every test is logged in <out>/tests.jsonl; a finished search writes
<out>/culprit.txt.  The build tree is left in --non-matching mode with all
units ours: run `python3 configure.py && ninja` afterwards.
"""

import signal
import argparse
import hashlib
import json
import subprocess
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(HERE.parent / "census"))

REPO = HERE.parent.parent

from symbols import parse_decomp_states  # noqa: E402


def all_equivalent(repo):
    return sorted(u for u, s in parse_decomp_states(Path(repo) / "configure.py").items()
                  if s == "equivalent")


class Tester:
    def __init__(self, args, universe):
        self.args = args
        self.universe = sorted(universe)
        self.out = Path(args.out).resolve()
        self.out.mkdir(parents=True, exist_ok=True)
        self.cache = {}
        self.log = open(self.out / "tests.jsonl", "a")
        for line in (self.out / "tests.jsonl").read_text().splitlines():
            rec = json.loads(line)
            self.cache[rec["key"]] = rec["fail"]
        self.n = 0

    def key(self, ours):
        return hashlib.sha1("\n".join(sorted(ours)).encode()).hexdigest()[:12]

    def build(self, ours):
        retail = sorted(set(self.universe) - set(ours))
        lst = self.out / "equiv_retail.txt"
        lst.write_text("".join(u + "\n" for u in retail))
        repo = Path(self.args.repo)
        subprocess.run([sys.executable, "configure.py", "--non-matching",
                        "--equiv-retail", str(lst)], cwd=repo, check=True,
                       stdout=subprocess.DEVNULL)
        t = time.time()
        r = subprocess.run([sys.executable, str(HERE / "fastlink.py")],
                           cwd=repo, capture_output=True, text=True)
        if r.returncode != 0:
            print(r.stdout[-3000:], r.stderr[-2000:])
            raise SystemExit("bisect: build failed")
        return lst, time.time() - t

    def fails(self, ours):
        ours = sorted(set(ours))
        k = self.key(ours)
        if k in self.cache:
            return self.cache[k]
        self.n += 1
        lst, build_s = self.build(ours)
        run_dir = self.out / ("t%03d-%s" % (len(self.cache), k))
        cmd = [sys.executable, str(HERE / "run.py"), "--build",
               str(Path(self.args.repo) / "build" / "GCNE7D" / "fastlink"), "--out", str(run_dir),
               "--equiv-retail", str(lst), "--clean", "--goal", self.args.goal,
               "--race-secs", str(self.args.race_secs),
               "--hang-secs", str(self.args.hang_secs),
               "--timeout", str(self.args.timeout)] + self.args.run_args.split()
        print("bisect: test %d: %d units ours (build %.0fs)" % (self.n, len(ours), build_s),
              flush=True)
        verdicts = []
        for attempt in range(self.args.repeat):
            subprocess.run(cmd, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
            res = json.loads((run_dir / "result.json").read_text())
            verdicts.append(res["verdict"])
            if res["verdict"] in self.args.fail_on:
                break
            if res["verdict"] == "error":
                continue
        fail = any(v in self.args.fail_on for v in verdicts)
        rec = {"key": k, "fail": fail, "verdicts": verdicts, "n": len(ours),
               "ours": ours if len(ours) <= 64 else None, "run": str(run_dir),
               "detail": res.get("detail"), "milestones": res.get("milestones")}
        self.log.write(json.dumps(rec) + "\n")
        self.log.flush()
        self.cache[k] = fail
        print("bisect:   -> %s %s %s" % ("FAIL" if fail else "pass", verdicts,
                                       res.get("milestones")), flush=True)
        return fail


def ddmin(test, cands, base=()):
    """Minimal subset M of cands with test(base + M) failing, given that
    test(base + cands) fails and test(base) passes."""
    cands = list(cands)
    if len(cands) == 1:
        return cands
    half = len(cands) // 2
    a, b = cands[:half], cands[half:]
    if test(list(base) + a):
        return ddmin(test, a, base)
    if test(list(base) + b):
        return ddmin(test, b, base)
    # Both halves are needed: find the part of each.
    ma = ddmin(test, a, list(base) + b)
    mb = ddmin(test, b, list(base) + ma)
    return ma + mb


def main():
    # A SIGTERM/SIGHUP unwinds like an exception, so the finally blocks stop
    # Dolphin and Xvfb (subprocess.run kills its child on the way out).
    for sig in (signal.SIGTERM, signal.SIGHUP):
        signal.signal(sig, lambda n, f: sys.exit(128 + n))
    ap = argparse.ArgumentParser(description=__doc__,
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--repo", default=str(REPO))
    ap.add_argument("--out", required=True)
    ap.add_argument("--units", help="candidate units, one per line")
    ap.add_argument("--from-run", help="run dir: candidates = its ours_entered_units")
    ap.add_argument("--keep", default=None,
                    help="units always linked from source (a known-good set to test on top of)")
    ap.add_argument("--keep-retail", default=None,
                    help="units never linked from source (known bad, not fixed yet)")
    ap.add_argument("--fail-on", default="crash,hang,stuck",
                    help="verdicts that count as failing (crash, hang, stuck, error)")
    ap.add_argument("--goal", default="race")
    ap.add_argument("--race-secs", type=float, default=60.0)
    ap.add_argument("--hang-secs", type=float, default=30.0)
    ap.add_argument("--timeout", type=float, default=900.0)
    ap.add_argument("--repeat", type=int, default=1,
                    help="runs per subset before it counts as passing")
    ap.add_argument("--run-args", default="", help="extra run.py arguments")
    ap.add_argument("--skip-checks", action="store_true",
                    help="do not re-test the full set and the empty set first")
    args = ap.parse_args()
    args.fail_on = set(args.fail_on.split(","))

    universe = all_equivalent(args.repo)
    if args.units:
        cands = [l.split("#")[0].strip() for l in Path(args.units).read_text().splitlines()]
        cands = [c for c in cands if c]
    elif args.from_run:
        res = json.loads((Path(args.from_run) / "result.json").read_text())
        cands = res.get("ours_entered_units") or universe
        # Units in the crash backtrace go first, so the first half tested
        # holds them.
        bt = (res.get("detail") or {}).get("ours_in_backtrace") or []
        cands = [u for u in bt if u in cands] + [u for u in cands if u not in bt]
    else:
        cands = universe
    keep = []
    if args.keep:
        keep = [l.split("#")[0].strip() for l in Path(args.keep).read_text().splitlines()]
        keep = [k for k in keep if k]
    never = set()
    if args.keep_retail:
        never = {l.split("#")[0].strip() for l in Path(args.keep_retail).read_text().splitlines()}
    cands = [c for c in cands if c in universe and c not in keep and c not in never]
    tester = Tester(args, universe)
    print("bisect: %d candidate units, %d kept" % (len(cands), len(keep)), flush=True)
    if not args.skip_checks:
        if not tester.fails(keep + cands):
            raise SystemExit("bisect: the full candidate set does not fail")
        if tester.fails(keep):
            raise SystemExit("bisect: fails without any candidate (retail or --keep is bad)")
    culprit = ddmin(tester.fails, cands, keep)
    (Path(args.out) / "culprit.txt").write_text("".join(u + "\n" for u in culprit))
    print("bisect: culprit: %s (%d tests run)" % (" ".join(culprit), tester.n))


if __name__ == "__main__":
    main()
