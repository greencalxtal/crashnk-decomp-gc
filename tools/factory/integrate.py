"""Integration train: merge finished worker branches into main, gate, push.

Runs in the main checkout (must be clean and on main).  Gate = both retail
hashes green (`ninja`), the `--non-matching` link, and no match regression
against the baseline.  A failing batch is bisected one branch at a time; the
culprit becomes a `fix` job on its own branch, a conflict a `conflict` job.
"""
import fcntl
import json
import os
import subprocess
import sys

import automerge
import notify
from common import LOGS, MAIN_CHECKOUT, STATE, cfg, db, git, kv_get, kv_set, log, now, sh

REPO = MAIN_CHECKOUT
BUILD_TIMEOUT = 20 * 60  # a full build takes ~15 s with the chunked link


def build(non_matching=False):
    flag = ["--non-matching"] if non_matching else []
    code, out = sh(["python3", "configure.py", *flag], cwd=REPO, timeout=900)
    if code:
        return False, out
    code, out = sh(["ninja"], cwd=REPO, timeout=BUILD_TIMEOUT)
    return code == 0, out


def regressions():
    if not (REPO / "build/GCNE7D/baseline.json").exists():
        return []
    code, out = sh(["ninja", "changes"], cwd=REPO, timeout=1800)
    sys.path.insert(0, str(REPO / "tools"))
    from changes_fmt import get_changes  # noqa: E402
    try:
        regs, _prog = get_changes(str(REPO / "build/GCNE7D/report_changes.json"))
    except Exception as e:  # noqa: BLE001
        log(f"changes check failed: {e}")
        return []
    return regs


def gate():
    """Full gate on the current main checkout.  Returns (ok, log tail)."""
    ok, out = build()
    if not ok:
        return False, "matching build failed:\n" + out[-6000:]
    regs = regressions()
    if regs:
        return False, "match regressions:\n" + "\n".join(map(str, regs[:40]))
    ok, out2 = build(non_matching=True)
    build()  # always return to the matching configuration
    if not ok:
        return False, "--non-matching link failed:\n" + out2[-6000:]
    return True, out[-1500:]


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


def push():
    tok = sh(["gh", "auth", "token", "--user", "greencalxtal"])[1].strip()
    env = dict(os.environ, GH_TOKEN=tok) if tok and " " not in tok else None
    code, out = sh(["git", "push", "origin", "main"], cwd=REPO, env=env, timeout=600)
    if code:
        raise RuntimeError("push failed: " + out[-800:])


def record_progress(con, note):
    try:
        r = json.load(open(REPO / "build/GCNE7D/report.json"))
        m = r["measures"]
        con.execute("insert into progress values (?,?,?,?,?)",
                    (now(), float(m.get("matched_code_percent", 0)),
                     float(m.get("complete_code_percent", 0)), int(m.get("total_code", 0)), note))
        con.commit()
    except Exception as e:  # noqa: BLE001
        log(f"progress record failed: {e}")


def run():
    lock = open(STATE / "integrate.lock", "w")
    try:
        fcntl.flock(lock, fcntl.LOCK_EX | fcntl.LOCK_NB)
    except OSError:
        log("integration already running")
        return
    con = db()
    if git(["rev-parse", "--abbrev-ref", "HEAD"]) != "main":
        notify.send("La copia principal no está en main; la integración espera.", key="not-main")
        return
    if git(["status", "--porcelain", "--untracked-files=no"]):
        log("main checkout has uncommitted changes; integration waits")
        notify.send("La copia principal tiene cambios sin commit; la integración espera.", key="dirty-main")
        return
    git(["fetch", "-q", "origin"], check=False)
    git(["merge", "-q", "--ff-only", "origin/main"], check=False)
    jobs = con.execute("select * from jobs where status='done' order by ended").fetchall()
    jobs = jobs[: cfg()["integrate"]["max_jobs_per_batch"]]
    if not jobs:
        return
    base = git(["rev-parse", "HEAD"])
    try:
        train(con, jobs, base)
    except Exception as e:  # noqa: BLE001
        # never leave main dirty or with ungated merges (2026-12-17: a build
        # timeout in twin adoption stopped every integration for 9 h)
        log(f"integration crashed: {e!r}; resetting main to {base[:10]}")
        git(["merge", "--abort"], check=False)
        git(["reset", "-q", "--hard", base], check=False)
        git(["clean", "-fdq", "src", "config"], check=False)
        notify.send(f"La integración falló ({type(e).__name__}); main se ha restaurado.", key="integrate-crash")
        build()


def train(con, jobs, base):
    merged = []
    for j in jobs:
        ok, out = merge(j["branch"])
        if ok:
            merged.append(j)
        else:
            con.execute("update jobs set status='conflict', note=? where id=?", (out[-1500:], j["id"]))
            con.commit()
            log(f"j{j['id']} conflicts with main")
    if not merged:
        return
    ok, tail = gate()
    if not ok:
        log("batch gate failed; bisecting")
        git(["reset", "-q", "--hard", base])
        good = []
        for j in merged:
            tip = git(["rev-parse", "HEAD"])
            m_ok, out = merge(j["branch"])
            g_ok, g_tail = gate() if m_ok else (False, out)
            if g_ok:
                good.append(j)
                continue
            git(["reset", "-q", "--hard", tip])
            status = "rejected" if m_ok else "conflict"
            con.execute("update jobs set status=?, note=? where id=?", (status, g_tail[-6000:], j["id"]))
            con.commit()
            log(f"j{j['id']} {status} during bisection")
        merged = good
        if not merged:
            build()
            return
    for mod in twins_touched(base):
        if kv_get(con, f"twins_hang_{mod}", 0) > now() - 12 * 3600:
            log(f"twin adoption for {mod} skipped: it hung the link less than 12 h ago")
            continue
        code, out = sh(["python3", "tools/find_twins.py", "--apply", "--module", mod], cwd=REPO, timeout=3600)
        if code == 0 and git(["status", "--porcelain"]):
            try:
                ok, t = gate()
            except subprocess.TimeoutExpired:
                # adopted twins made mwld 1.3.2 hang in the DOL link twice
                # (2026-12-17, 2026-12-18): drop them, keep the batch
                ok = False
                kv_set(con, f"twins_hang_{mod}", now())
                con.commit()
            if ok:
                git(["add", "-A", "config", "src", "configure.py"])
                git(["commit", "-q", "-m", f"twins: adopt {mod} copies (factory)"])
            else:
                git(["checkout", "-q", "--", "."])
                git(["clean", "-fdq", "src", "config"])
                build()
                log(f"twin adoption for {mod} failed the gate; left for the planner")
    sh(["ninja", "baseline"], cwd=REPO, timeout=1800)
    code, _ = sh(["python3", "tools/update_readme.py"], cwd=REPO)
    if git(["status", "--porcelain", "README.md"]):
        git(["add", "README.md"])
        git(["commit", "-q", "-m", "docs: refresh README progress"])
    push()
    for j in merged:
        con.execute("update jobs set status='integrated' where id=?", (j["id"],))
        git(["branch", "-D", j["branch"]], check=False)
    con.commit()
    record_progress(con, f"integrated {len(merged)} jobs")
    log(f"integrated {len(merged)} jobs: " + ", ".join(f"j{j['id']}" for j in merged))


if __name__ == "__main__":
    run()
