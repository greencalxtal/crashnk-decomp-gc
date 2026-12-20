"""Worker slots: one persistent git worktree each, one job at a time."""
import json
import os
import re
import signal
import subprocess
import time
from pathlib import Path

import card
import usage
from common import LOGS, MAIN_CHECKOUT, SLOTS_DIR, STATE, cfg, git, kv_get, kv_set, log, now, orca, sh

CLAIM_ONLY = False   # set by `fac claim`: prepare the slot and the card, start no process
LINKS = ["orig/GCNE7D/sys", "build/tools", "build/compilers"]
LIMIT_PATTERNS = [
    (re.compile(r"ProviderModelNotFoundError|Model not found|model_not_found|Unknown model|"
                r"issue with the selected model|may not exist or you may not have access", re.I), "model_missing"),
    (re.compile(r"Free usage limit reached|monthly usage limit reached|usage limit reached", re.I), "provider_limit"),
    (re.compile(r"You've hit your .*limit|rate_limit|error type rate_limit", re.I), "provider_limit"),
    (re.compile(r"Endpoint is unavailable|server_error|ECONNRESET|overloaded", re.I), "provider_error"),
    (re.compile(r"Internal server error|Bad gateway|Service unavailable|Gateway time-?out|"
                r"HTTP/?\s*5\d\d|status(?: code)?\s*[:=]?\s*5\d\d|Too many requests|"
                r"status(?: code)?\s*[:=]?\s*429", re.I), "provider_error"),
]


def slot_path(name):
    return SLOTS_DIR / f"fac-{name}"


def ensure_slot(name):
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


def release_branch(branch, keep):
    """Detach any other worktree that still has `branch` checked out."""
    cur = None
    for line in git(["worktree", "list", "--porcelain"]).splitlines():
        if line.startswith("worktree "):
            cur = line[9:]
        elif line == f"branch refs/heads/{branch}" and cur and Path(cur) != Path(keep):
            git(["checkout", "-q", "--detach"], cwd=cur, check=False)


def prepare_branch(path, branch, fresh):
    git(["reset", "--hard", "-q"], cwd=path)
    git(["clean", "-fdq"], cwd=path)          # ignored files (build/, orig links) stay
    if fresh:
        git(["checkout", "-q", "-B", branch, "origin/main"], cwd=path)
    else:
        release_branch(branch, path)
        git(["checkout", "-q", branch], cwd=path)
    sh(["python3", "configure.py"], cwd=path, timeout=600)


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
    prepare_branch(path, job["branch"], fresh=job["kind"] in ("decomp", "task"))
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
    if in_orca():
        return launch_orca(con, job, path, prompt, brief, logf)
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


# ---------------------------------------------------------------- Orca mode
def in_orca():
    """True when the loop runs inside an Orca terminal (it is then the Run's coordinator)."""
    return bool(os.environ.get("ORCA_TERMINAL_HANDLE") or os.environ.get("ORCA_PANE_KEY")) \
        and os.environ.get("CNK_FACTORY_NO_ORCA") != "1"


def ensure_run(con):
    rid = kv_get(con, "orca_run")
    term = os.environ.get("ORCA_TERMINAL_HANDLE", "")
    if rid and kv_get(con, "orca_run_terminal", term) == term:
        return rid
    code, d = orca("orchestration", "run-create", "--environment", "local",
                   "--objective", "CNK decomp factory (tools/factory): automatic batches")
    m = re.search(r"run_[0-9a-f]{8,}", json.dumps(d))
    if code or not m:
        raise RuntimeError("run-create failed: " + json.dumps(d)[:600])
    kv_set(con, "orca_run", m.group(0))
    kv_set(con, "orca_run_terminal", term)
    log(f"Orca run {m.group(0)} created")
    return m.group(0)


def short_model(m):
    return m.split("/")[-1].replace("claude-", "").replace("-free", "")


def launch_orca(con, job, path, prompt, brief, logf):
    rid = ensure_run(con)
    spec = prompt.with_suffix(".spec.md")
    spec.write_text(Path(brief).read_text() + "\n\n" + Path(prompt).read_text())
    kind = job["kind"]
    what = (job.get("subsystem") or "tool task") if kind == "task" else \
        f"{job['module'].upper()} 0x{job['start']:X} {job['bytes'] / 1024:.1f} KB {job['cls']}"
    title = f"j{job['id']} {kind}: {what}"[:90]
    args = ["orchestration", "worker-start", "--environment", "local", "--run", rid,
            "--spec-file", str(spec), "--worktree", f"path:{path}",
            "--agent", "opencode" if job["provider"] == "opencode" else "claude",
            "--model", job["model"], "--task-title", title,
            "--timeout-ms", "180000"]
    if job["provider"] == "claude" and job.get("effort"):
        args += ["--effort", job["effort"]]
    code, d = orca(*args, timeout=240)
    txt = json.dumps(d)
    disp = re.search(r"ctx_[0-9a-f]{8,}", txt)
    task = re.search(r"task_[0-9a-f]{8,}", txt)
    if code or not disp:
        raise RuntimeError("worker-start failed: " + txt[:800])
    logf.write_text(txt + "\n")
    con.execute("update jobs set pid=NULL, log=?, worktree=?, started=?, status='running', dispatch=?, task=? where id=?",
                (str(logf), str(path), now(), disp.group(0), task.group(0) if task else None, job["id"]))
    con.commit()
    log(f"j{job['id']} started as Orca worker {disp.group(0)} on {job['slot']} ({job['model']}): {title}")
    return None


SETTLED = {"succeeded", "failed", "stopped", "cancelled", "canceled", "completed", "done", "exited", "lost"}


def orca_state(job):
    """Settlement state of an Orca dispatch, or 'running'."""
    code, d = orca("orchestration", "worker-show", "--dispatch", job["dispatch"])
    txt = json.dumps(d)
    r = d.get("result") if isinstance(d, dict) else None
    if isinstance(r, dict) and (r.get("liveness") in ("dead", "exited", "gone") or r.get("stopReason")):
        return r.get("stopReason") or r["liveness"]
    for key in ("state", "status", "settlement"):
        for m in re.finditer(rf'"{key}"\s*:\s*"([a-z_]+)', txt):
            if m.group(1) in SETTLED:
                return m.group(1)
    return "running"


def orca_collect(job):
    """Save the worker's recent output to its log (for limit detection and the history)."""
    code, d = orca("orchestration", "worker-read", "--dispatch", job["dispatch"], "--limit", "400", timeout=120)
    try:
        with open(job["log"], "a") as f:
            f.write(json.dumps(d)[-200000:] + "\n")
    except OSError:
        pass


def orca_stop(job, why):
    orca("orchestration", "worker-stop", "--dispatch", job["dispatch"])
    log(f"j{job['id']} stopped: {why}")


def orca_nudge(job, text):
    orca("orchestration", "send", "--environment", "local", "--to", f"dispatch:{job['dispatch']}",
         "--subject", "factory", "--body", text)
