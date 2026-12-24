"""Integration train: merge finished worker branches into main, gate, push.

Runs in its own worktree (`fac-integrate`, detached at origin/main), so a dirty
main checkout cannot stop it and nobody can commit on top of merges that have
not passed the gate yet (2026-12-20: the planner did, and pushed 24 of them).
Gate = both retail hashes green (`ninja`), the `--non-matching` link, and no
match regression against the baseline.  A failing batch is split in halves; the
culprit becomes a `fix` job on its own branch, a conflict a `conflict` job.

`fac finish`, `next` and `submit` start it, and it goes on until no job is
`done`.  A branch that is in main is deleted, here and on origin.

A verified behaviour fix may lower the score of a function that did not match
anyway: a `Score-drop: <function> <why>` line in its commit message lets that
one function through.  A lost match never passes.
"""
import fcntl
import json
import os
import re
import subprocess
import sys

import automerge
import common
import notify
import workers
from common import MAIN_CHECKOUT, STATE, cfg, db, kv_get, kv_set, log, now, sh

REPO = workers.slot_path("integrate")
BASELINE = REPO / "build/GCNE7D/baseline.json"
REPORT = REPO / "build/GCNE7D/report.json"
BUILD_TIMEOUT = 10 * 60  # a build from scratch takes ~70 s with the chunked link


def git(args, check=True):
    return common.git(args, cwd=REPO, check=check)


def build(non_matching=False):
    flag = ["--non-matching"] if non_matching else []
    code, out = sh(["python3", "configure.py", *flag], cwd=REPO, timeout=900)
    if code:
        return False, out
    code, out = sh(["ninja"], cwd=REPO, timeout=BUILD_TIMEOUT)
    return code == 0, out


def measures(report):
    """({(module, address): (fuzzy %, name)}, matched data bytes of the hand-written units)."""
    funcs, data = {}, 0
    for u in report["units"]:
        meta = u.get("metadata", {})
        if meta.get("auto_generated"):
            continue  # dtk placeholders: carving a unit out of one is not a loss
        data += int(u.get("measures", {}).get("matched_data", 0))
        for f in u.get("functions", []):
            key = (meta.get("module_name"), f["metadata"]["virtual_address"])
            funcs[key] = (f.get("fuzzy_match_percent", 0.0), f["name"])
    return funcs, data


def lost(old, new, waived=()):
    """Matches that `new` lost. Keyed by address: renaming a symbol or merging two units loses nothing."""
    (old_f, old_data), (new_f, new_data) = measures(old), measures(new)
    out = []
    for key, (pct, name) in old_f.items():
        got = new_f.get(key, (0.0, ""))[0]
        if got < pct - 0.005 and not (name in waived and 0 < got and pct < 100):
            out.append(f"{key[0]} {name}: {pct:.2f}% -> {got:.2f}%")
    if new_data < old_data:
        out.append(f"matched data of hand-written units: {old_data} -> {new_data} bytes")
    return out


def waivers(messages):
    return set(re.findall(r"^Score-drop: (\S+) \S", messages, re.M))


def regressions():
    waived = waivers(git(["log", "--format=%B", "origin/main..HEAD"]))
    if waived:
        log("score drops accepted by commit message: " + ", ".join(sorted(waived)))
    return lost(json.loads(BASELINE.read_text()), json.loads(REPORT.read_text()), waived)


def gate():
    """Full gate on the integration worktree.  Returns (ok, log tail)."""
    try:
        ok, out = build()
        if not ok:
            return False, "matching build failed:\n" + out[-6000:]
        regs = regressions()
        if regs:
            return False, "match regressions:\n" + "\n".join(regs[:40])
        ok, out2 = build(non_matching=True)
        build()  # always return to the matching configuration
    except subprocess.TimeoutExpired as e:
        return False, f"timeout: {e}"
    if not ok:
        return False, "--non-matching link failed:\n" + out2[-6000:]
    return True, out[-1500:]


def save_baseline(con):
    sh(["ninja", "baseline"], cwd=REPO, timeout=1800)
    kv_set(con, "baseline_commit", git(["rev-parse", "HEAD"]))


def merge(branch):
    code, out = sh(["git", "-c", "merge.conflictStyle=diff3", "merge", "--no-ff", "--no-edit", branch],
                   cwd=REPO, timeout=600)
    if code:
        # parallel workers add neighbouring units: take both sides (the gate
        # still has to pass); a conflict with a real edit stays a conflict job
        if automerge.resolve(REPO):
            log(f"{branch}: additive conflicts resolved")
            return True, out
        sh(["git", "merge", "--abort"], cwd=REPO)
        return False, out
    return True, out


def twins_touched(base):
    files = git(["diff", "--name-only", base, "HEAD"])
    mods = set()
    for f in files.splitlines():
        if f.endswith(".tpl") and "/twins/" in f:
            mods.add("rel" if f.startswith("src/rel/") else "dol")
    return mods


def git_push(*refs):
    tok = sh(["gh", "auth", "token", "--user", "greencalxtal"])[1].strip()
    env = dict(os.environ, GH_TOKEN=tok) if tok and " " not in tok else None
    return sh(["git", "push", "origin", *refs], cwd=REPO, env=env, timeout=600)


def push():
    for _ in range(3):
        code, out = git_push("HEAD:main")
        if not code:
            return
        # somebody pushed meanwhile: take it in and gate the result again
        git(["fetch", "-q", "origin"])
        git(["merge", "-q", "--no-edit", "origin/main"])
        ok, tail = gate()
        if not ok:
            raise RuntimeError("gate failed after merging the new origin/main: " + tail[-800:])
    raise RuntimeError("push failed: " + out[-800:])


def drop_branches(con):
    """Delete the factory and submitted branches that are wholly in origin/main and that no job still needs."""
    def merged(where):
        return git(["for-each-ref", f"--format=%(refname:lstrip={where.count('/') + 1})",
                    "--merged", "origin/main", where]).split()
    # listed before the jobs are read: a job is recorded as running before its branch exists
    local, remote = merged("refs/heads"), merged("refs/remotes/origin")
    busy = {r[0] for r in con.execute(
        "select branch from jobs where status in ('running','done','rejected','conflict')")}
    ours = {r[0] for r in con.execute("select branch from jobs where status='integrated'")}

    def mine(b):
        return b not in busy | {"main"} and (b in ours or b.startswith("factory/"))
    local, remote = sorted(filter(mine, local)), sorted(filter(mine, remote))
    for b in local:
        workers.release_branch(b, REPO)     # a slot or a session still has it checked out
        code, out = sh(["git", "branch", "-D", b], cwd=REPO)
        if code:
            log(f"branch {b} not deleted: {out.strip()[-200:]}")
    if remote:
        code, out = git_push("--delete", *remote)
        if code:
            log(f"remote branches not deleted: {out.strip()[-200:]}")
    if local or remote:
        log(f"deleted {len(local)} branches ({len(remote)} on origin) that are in main")


def update_main_checkout():
    """Fast-forward the main checkout (the queue reads it); local edits in other files survive."""
    code, out = 1, "it is not on main"
    if common.git(["rev-parse", "--abbrev-ref", "HEAD"]) == "main":
        code, out = sh(["git", "merge", "-q", "--ff-only", "origin/main"], cwd=MAIN_CHECKOUT)
    if code:
        log("main checkout not updated: " + out[-300:])
        notify.send("La copia principal no se ha podido poner al día con origin/main.", key="main-behind")
        return
    # in the background, ~25 s: the gate does not wait for it. --force: a merge may delete code
    with open(STATE / "logs/graphify.log", "w") as out:
        subprocess.Popen(["flock", str(STATE / "graphify.lock"), "nice", "-n", "19", "graphify", "update", ".", "--force"],
                         cwd=MAIN_CHECKOUT, stdin=subprocess.DEVNULL, stdout=out, stderr=out, start_new_session=True)


def record_progress(con, note):
    try:
        m = json.loads(REPORT.read_text())["measures"]
        con.execute("insert into progress values (?,?,?,?,?)",
                    (now(), float(m.get("matched_code_percent", 0)),
                     float(m.get("complete_code_percent", 0)), int(m.get("total_code", 0)), note))
        con.commit()
    except Exception as e:  # noqa: BLE001
        log(f"progress record failed: {e}")


def waiting(con):
    return con.execute("select count(*) from jobs where status='done'").fetchone()[0]


def run():
    """Batches until nothing waits. Checked after the lock is free: a job that ends just then is not left behind."""
    while batch() and waiting(db()):
        pass


def batch():
    """One train; False when it could not run (another one is running, nothing to do, or it crashed)."""
    lock = open(STATE / "integrate.lock", "w")
    try:
        fcntl.flock(lock, fcntl.LOCK_EX | fcntl.LOCK_NB)
    except OSError:
        log("integration already running")
        return False
    con = db()
    jobs = con.execute("select * from jobs where status='done' order by ended").fetchall()
    jobs = jobs[: cfg()["integrate"]["max_jobs_per_batch"]]
    if not jobs:
        return False
    workers.ensure_slot("integrate")
    git(["fetch", "-q", "origin"])
    git(["merge", "--abort"], check=False)  # left by an interrupted run
    git(["checkout", "-q", "--detach", "-f", "origin/main"])
    git(["clean", "-fdq", "src", "config"])
    base = git(["rev-parse", "HEAD"])
    try:
        if not BASELINE.exists() or kv_get(con, "baseline_commit") != base:
            build()   # main moved outside the train (or a push failed): measure what is really there
            save_baseline(con)
        train(con, jobs, base)
        drop_branches(con)
        return True
    except Exception as e:  # noqa: BLE001
        # nothing was pushed; the next run starts again from origin/main
        log(f"integration crashed: {e!r}")
        notify.send(f"La integración falló ({type(e).__name__}); main no se ha tocado.", key="integrate-crash")
        return False
    finally:
        lock.close()


def settle(con, jobs):
    """Merge and gate `jobs` on HEAD, halving a batch that fails.  Returns the ones that stay."""
    tip = git(["rev-parse", "HEAD"])
    merged, clashed = [], []
    for j in jobs:
        ok, out = merge(j["branch"])
        (merged if ok else clashed).append((j, out))
    merged = [j for j, _ in merged]
    ok, tail = gate() if merged else (True, "")
    if ok:
        for j, out in clashed:
            con.execute("update jobs set status='conflict', note=? where id=?", (out[-1500:], j["id"]))
            con.commit()
            log(f"j{j['id']} conflicts with main")
        return merged
    git(["reset", "-q", "--hard", tip])
    # a clash may have been with a branch that the reset just dropped: merge it again afterwards
    retry = [j for j, _ in clashed]
    if len(merged) == 1:
        con.execute("update jobs set status='rejected', note=? where id=?", (tail[-6000:], merged[0]["id"]))
        con.commit()
        log(f"j{merged[0]['id']} rejected by the gate")
        return settle(con, retry) if retry else []
    log(f"gate failed for {len(merged)} jobs; splitting")
    mid = len(merged) // 2
    kept = settle(con, merged[:mid]) + settle(con, merged[mid:])
    return kept + (settle(con, retry) if retry else [])


def train(con, jobs, base):
    merged = settle(con, jobs)
    if not merged:
        return
    for mod in twins_touched(base):
        if kv_get(con, f"twins_hang_{mod}", 0) > now() - 12 * 3600:
            log(f"twin adoption for {mod} skipped: it hung the link less than 12 h ago")
            continue
        code, out = sh(["python3", "tools/find_twins.py", "--apply", "--module", mod], cwd=REPO, timeout=3600)
        if code:
            log(f"twin adoption for {mod} did not run: {out[-300:].strip()}")
        elif git(["status", "--porcelain"]):
            ok, tail = gate()
            if tail.startswith("timeout"):
                # adopted twins made mwld 1.3.2 hang in the DOL link twice
                # (2026-12-17, 2026-12-18): drop them, keep the batch
                kv_set(con, f"twins_hang_{mod}", now())
            if ok:
                git(["add", "-A", "config", "src", "configure.py"])
                git(["commit", "-q", "-m", f"twins: adopt {mod} copies (factory)"])
            else:
                git(["checkout", "-q", "--", "."])
                git(["clean", "-fdq", "src", "config"])
                why = [l.strip() for l in tail.splitlines() if re.search(r"error|fail|multiply|overlap|timeout", l, re.I)]
                log(f"twin adoption for {mod} failed the gate; left for the planner: {' | '.join(why)[:600]}")
                build()  # the next module reads this build: it must not hold the dropped copies
    build()  # a rejected half leaves the report of another tree
    sh(["python3", "tools/update_readme.py"], cwd=REPO)
    if git(["status", "--porcelain", "README.md"]):
        git(["add", "README.md"])
        git(["commit", "-q", "-m", "docs: refresh README progress"])
    push()
    save_baseline(con)  # only now: a failed push must not leave unpushed matches in the baseline
    update_main_checkout()
    for j in merged:
        con.execute("update jobs set status='integrated' where id=?", (j["id"],))
    con.commit()
    names = ", ".join(j["branch"] for j in merged)
    record_progress(con, f"{git(['rev-parse', '--short', 'HEAD'])}: {names}")
    log(f"integrated {len(merged)} jobs: {names}")


if __name__ == "__main__":
    run()
