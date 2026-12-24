"""Worker slots: one persistent git worktree each, one job at a time."""
import os
import re
import signal
import subprocess
import time
from pathlib import Path

import card
import usage
from common import LEGACY_SLOTS, LOGS, MAIN_CHECKOUT, SLOTS_DIR, STATE, cfg, git, log, now, sh

CLAIM_ONLY = False   # set by `fac claim`: prepare the slot and the card, start no process
LINKS = ["orig/GCNE7D/sys", "build/tools", "build/compilers"]
LIMIT_PATTERNS = [
    (re.compile(r"ProviderModelNotFoundError|Model not found|model_not_found|Unknown model|"
                r"issue with the selected model|may not exist or you may not have access", re.I), "model_missing"),
    (re.compile(r"Free usage limit reached|monthly usage limit reached|usage limit reached", re.I), "provider_limit"),
    (re.compile(# not bare rate_limit: every stream-json log has "rate_limit_event" lines
                r"You've hit your .*limit|rate_limit_error|error type rate_limit", re.I), "provider_limit"),
    (re.compile(r"Endpoint is unavailable|server_error|ECONNRESET|overloaded", re.I), "provider_error"),
    (re.compile(r"Internal server error|Bad gateway|Service unavailable|Gateway time-?out|"
                r"HTTP/?\s*5\d\d|status(?: code)?\s*[:=]?\s*5\d\d|Too many requests|"
                r"status(?: code)?\s*[:=]?\s*429", re.I), "provider_error"),
]


def slot_path(name):
    new = SLOTS_DIR / f"fac-{name}"
    old = LEGACY_SLOTS / new.name if LEGACY_SLOTS else None
    return old if old and old.exists() and not new.exists() else new


def ensure_slot(name):
    path = slot_path(name)
    # not "integrate": integrate.py has already fixed its path when it gets here
    if name != "integrate" and path.parent == LEGACY_SLOTS:
        SLOTS_DIR.mkdir(parents=True, exist_ok=True)
        git(["worktree", "move", str(path), str(SLOTS_DIR / path.name)])
        path = slot_path(name)
    if not path.exists():
        path.parent.mkdir(parents=True, exist_ok=True)
        git(["worktree", "add", "--detach", str(path), "origin/main"])
    for rel in LINKS:
        dst = path / rel
        if not dst.exists():
            dst.parent.mkdir(parents=True, exist_ok=True)
            os.symlink(MAIN_CHECKOUT / rel, dst)
    return path


def release_branch(branch, keep, slots_only=False):
    """Detach the other worktrees that have `branch` checked out; returns the ones that still hold it."""
    cur, held = None, []
    slots = {d.resolve() for d in (SLOTS_DIR, LEGACY_SLOTS) if d}
    for line in git(["worktree", "list", "--porcelain"]).splitlines():
        if line.startswith("worktree "):
            cur = line[9:]
        elif line == f"branch refs/heads/{branch}" and cur and Path(cur) != Path(keep):
            if slots_only and Path(cur).resolve().parent not in slots:
                held.append(cur)      # a session's worktree: not ours to move
                continue
            git(["checkout", "-q", "--detach"], cwd=cur, check=False)
            if git(["branch", "--show-current"], cwd=cur, check=False) == branch:
                held.append(cur)      # e.g. an unresolved merge there
    return held


def prepare_branch(path, branch, fresh, copy=None):
    """Check `branch` out in the slot; returns the branch used, `copy` if another worktree keeps `branch`."""
    git(["reset", "--hard", "-q"], cwd=path)
    git(["clean", "-fdq"], cwd=path)          # ignored files (build/, orig links) stay
    if fresh:
        git(["checkout", "-q", "-B", branch, "origin/main"], cwd=path)
    elif release_branch(branch, path, slots_only=True):
        git(["checkout", "-q", "-B", copy, branch], cwd=path)
        log(f"{branch} is checked out elsewhere: retrying on the copy {copy}")
        branch = copy
    else:
        git(["checkout", "-q", branch], cwd=path)
    sh(["python3", "configure.py"], cwd=path, timeout=600)
    return branch


def command(job, prompt_file, brief_file):
    if job["provider"] == "opencode":
        text = Path(brief_file).read_text() + "\n\n" + Path(prompt_file).read_text()
        return ["opencode", "run", "--model", job["model"], "--auto", "--archived",
                "--title", f"cnk factory j{job['id']}", text]
    w = cfg()["worker"]
    effort = ["--effort", job["effort"]] if job.get("effort") else []   # no effort set: the CLI default
    return ["claude", "-p", "--model", job["model"], *effort,
            *usage.LEAN, "--dangerously-skip-permissions",
            "--max-turns", str(w["claude_max_turns"]),
            "--output-format", "stream-json", "--verbose",
            "--append-system-prompt-file", str(brief_file),
            Path(prompt_file).read_text()]


def launch(con, job):
    path = ensure_slot(job["slot"])
    job["branch"] = prepare_branch(path, job["branch"], job["kind"] in ("decomp", "task"), f"factory/j{job['id']}")
    con.execute("update jobs set branch=? where id=?", (job["branch"], job["id"]))
    con.commit()
    cards = STATE / "cards"
    cards.mkdir(parents=True, exist_ok=True)
    prompt = cards / f"j{job['id']}.md"
    w = cfg()["worker"]
    minutes = (w.get("task_max_minutes", 240) if job["kind"] == "task" else w["max_minutes"]) - 15
    prompt.write_text(card.render(job, minutes))
    brief = cards / "worker-brief.md"
    brief.write_text(card.brief())
    if CLAIM_ONLY:
        con.execute("update jobs set worktree=? where id=?", (str(path), job["id"]))
        con.commit()
        log(f"j{job['id']} claimed on {job['slot']} for {job['model']}: {job['module']} 0x{job['start']:X} {job['bytes']} B")
        return None
    LOGS.mkdir(parents=True, exist_ok=True)
    logf = LOGS / f"j{job['id']}.log"
    env = dict(os.environ, CNK_FACTORY_JOB=str(job["id"]))
    with open(logf, "w") as out:
        p = subprocess.Popen(command(job, prompt, brief), cwd=path, stdin=subprocess.DEVNULL,
                             stdout=out, stderr=subprocess.STDOUT, env=env,
                             start_new_session=True)
    con.execute("update jobs set pid=?, log=?, worktree=?, started=?, status='running' where id=?",
                (p.pid, str(logf), str(path), now(), job["id"]))
    con.commit()
    log(f"j{job['id']} started on {job['slot']} ({job['model']}): {job['module']} "
        f"0x{job['start']:X}..0x{job['end']:X} {job['bytes']} B {job['cls']}")
    return p.pid


def alive(pid):
    try:
        os.kill(pid, 0)
    except OSError:
        return False
    try:   # reap our own zombie children
        r, _ = os.waitpid(pid, os.WNOHANG)
        return r == 0
    except ChildProcessError:
        return Path(f"/proc/{pid}").exists() and "zombie" not in Path(f"/proc/{pid}/status").read_text().lower()


def last_activity(job):
    t = 0
    for p in [job["log"]]:
        if p and os.path.exists(p):
            t = max(t, os.path.getmtime(p))
    wt = Path(job["worktree"] or "")
    for sub in ("src", "include", "config", "docs", ".git/index"):
        q = wt / sub
        if not q.exists():
            continue
        if q.is_file():
            t = max(t, q.stat().st_mtime)
            continue
        for root, _dirs, files in os.walk(q):
            for f in files:
                try:
                    t = max(t, os.path.getmtime(os.path.join(root, f)))
                except OSError:
                    pass
    return t


def kill(job, why):
    try:
        os.killpg(job["pid"], signal.SIGTERM)
        time.sleep(5)
        os.killpg(job["pid"], signal.SIGKILL)
    except OSError:
        pass
    log(f"j{job['id']} killed: {why}")


def save_patch(job):
    """Keep uncommitted work (new files too) that the next prepare_branch() would discard; returns its path."""
    git(["add", "-AN", "src", "include", "config", "configure.py", "docs", "tools"], cwd=job["worktree"], check=False)
    diff = sh(["git", "diff", "HEAD"], cwd=job["worktree"])[1]      # unstripped: a patch may end in a blank context line
    if not diff.strip():
        return None
    p = STATE / "patches" / f"j{job['id']}.patch"
    p.parent.mkdir(parents=True, exist_ok=True)
    p.write_text(diff)
    return p


def classify_log(job):
    if not job["log"]:      # claimed by a subagent: there is no log file
        return None, ""
    try:
        tail = Path(job["log"]).read_text(errors="replace")[-20000:]
    except OSError:
        return None, ""
    for rx, kind in LIMIT_PATTERNS:
        if rx.search(tail):
            return kind, tail
    return None, tail


def finish(con, job, status_hint, note=""):
    """Called when the worker is gone: count commits, classify, free the slot."""
    commits, patch = 0, None
    if job["worktree"]:
        out = git(["rev-list", "--count", f"origin/main..{job['branch']}"], cwd=job["worktree"], check=False)
        commits = int(out) if out.isdigit() else 0
        patch = save_patch(job)
    if job["provider"] == "claude" and job["log"]:
        for line in Path(job["log"]).read_text(errors="replace").splitlines():
            if '"rate_limit_event"' in line:
                usage.update_from_line(con, line)
    kind, tail = classify_log(job)
    if commits:
        status = "done"
    elif kind in ("provider_limit", "provider_error", "model_missing"):
        status = kind
    else:
        status = "empty" if status_hint == "exited" else status_hint
    note = note or (tail.strip().splitlines()[-1][:300] if tail.strip() else "")
    if patch:
        note = f"uncommitted work in {patch}; {note}"
    con.execute("update jobs set status=?, ended=?, commits=?, note=? where id=?",
                (status, now(), commits, note, job["id"]))
    con.commit()
    log(f"j{job['id']} {status}: {commits} commits ({job['model']})")
    return status

