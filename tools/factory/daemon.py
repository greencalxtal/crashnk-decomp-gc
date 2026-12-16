"""The factory loop: reap, watchdog, follow-ups, integrate, dispatch, digest."""
import itertools
import json
import re
import subprocess
import sys
import time
from pathlib import Path

import notify
import usage
import workers
import workqueue
from common import LOGS, MAIN_CHECKOUT, STATE, cfg, db, kv_get, kv_set, log, now

LEASING = ("running", "done", "conflict", "rejected", "parked")
REAL_ATTEMPT = ("integrated", "empty", "killed", "failed", "rejected", "conflict", "superseded", "parked")
COOLDOWN = {"provider_limit": 6 * 3600, "provider_error": 20 * 60, "model_missing": 12 * 3600}
WAIT = -1   # choose_tier: nothing usable right now, but the unit is not exhausted (do not park it)
PROVIDER_FAIL = ("provider_limit", "provider_error")


def jobs(con, where="1", args=()):
    return [dict(r) for r in con.execute(f"select * from jobs where {where}", args)]


def leases(con):
    return [(j["module"], j["start"], j["end"]) for j in jobs(con, f"status in {LEASING}")]


# ---------------------------------------------------------------- reaping
def unit_streak(con, module, start, end):
    """Consecutive opencode provider failures of a unit, newest first (any other outcome ends the run)."""
    rows = con.execute('select id, status, provider, model, ended from jobs where module=? and start=? and "end"=?'
                       ' and status != \'running\' order by id desc', (module, start, end)).fetchall()
    out = []
    for r in rows:
        if r["status"] not in PROVIDER_FAIL or r["provider"] != "opencode":
            break
        out.append(dict(r))
    return out


def model_streak(streak):
    """The failures on the newest model only (they reset when the unit moves to a fallback)."""
    if not streak:
        return []
    return list(itertools.takewhile(lambda r: r["model"] == streak[0]["model"], streak))


def _record_cooldown(con, j, status):
    """Retry the same model first; cool it down (and fall back) only once retries are used up."""
    if status not in COOLDOWN:
        return
    if status == "model_missing":
        msg = f"{j['model']} no está disponible (modelo no encontrado); lo aparto {COOLDOWN[status] // 3600} h."
    elif j["provider"] == "opencode":
        r = cfg().get("provider_retry", {})
        max_r = r.get("max_retries", 3)
        fails = len(model_streak(unit_streak(con, j["module"], j["start"], j["end"])))
        if fails <= max_r:
            log(f"j{j['id']} {status} on {j['model']}: retry {fails}/{max_r} after backoff")
            return
        msg = f"{j['model']} ha fallado {fails} veces seguidas ({status}); paso al siguiente modelo."
    else:
        msg = f"{j['model']} ha llegado a su límite de uso; paso al siguiente modelo."
    cool = kv_get(con, "cooldown", {})
    cool[j["model"]] = now() + COOLDOWN[status]
    kv_set(con, "cooldown", cool)
    log(f"{j['model']} cooled down for {COOLDOWN[status] // 60} min ({status})")
    notify.send(msg, key=f"fallback-{j['model']}", every_hours=1)


def reap(con):
    w = cfg()["worker"]
    mail = read_mail(con)
    for j in jobs(con, "status='running'"):
        if j.get("dispatch"):
            reap_orca(con, j, w, mail.get(j["dispatch"], []))
            continue
        if not j["pid"] or not workers.alive(j["pid"]):
            status = workers.finish(con, j, "exited")
            _record_cooldown(con, j, status)
            continue
        age = now() - (j["started"] or now())
        idle = now() - workers.last_activity(j)
        limit = 60 * (w.get("task_max_minutes", 240) if j["kind"] == "task" else w["max_minutes"])
        if age > limit or idle > 60 * w["stall_minutes"]:
            why = "time budget" if age > limit else f"no activity for {idle // 60} min"
            workers.kill(j, why)
            workers.finish(con, j, "killed")


def read_mail(con):
    """Take the Run's mail (worker_done, escalations) and group it by dispatch."""
    rid = kv_get(con, "orca_run")
    if not rid or not workers.in_orca():
        return {}
    code, d = workers.orca("orchestration", "check", "--run", rid)
    out = {}
    for m in _messages(d):
        txt = json.dumps(m)
        disp = re.search(r"ctx_[0-9a-f]{8,}", txt)
        if disp:
            out.setdefault(disp.group(0), []).append(m)
    return out


def _messages(d):
    if isinstance(d, dict):
        if "subject" in d and ("type" in d or "body" in d):
            yield d
        for v in d.values():
            yield from _messages(v)
    elif isinstance(d, list):
        for v in d:
            yield from _messages(v)


def reap_orca(con, j, w, mail):
    stopped = any(m.get("stopReason") in ("exited",) or m.get("type") == "worker_done" for m in mail)
    state = workers.orca_state(j)
    if stopped or state != "running":
        workers.orca_collect(j)
        status = workers.finish(con, j, "exited")
        _record_cooldown(con, j, status)
        return
    limit = 60 * (w.get("task_max_minutes", 240) if j["kind"] == "task" else w["max_minutes"])
    age = now() - (j["started"] or now())
    esc = [m for m in mail if m.get("type") == "escalation"]
    quiet = any(re.search(r"quiet|no progress", str(m.get("subject", "")), re.I) for m in esc)
    limited = any(re.search(r"usage limit", str(m.get("subject", "")), re.I) for m in esc)
    if limited and j["provider"] == "opencode":
        workers.orca_stop(j, "provider usage limit")
        workers.orca_collect(j)
        status = workers.finish(con, j, "exited")
        _record_cooldown(con, j, status)
        return
    if age > limit:
        workers.orca_stop(j, "time budget")
        workers.orca_collect(j)
        workers.finish(con, j, "killed")
        return
    if quiet:
        if (j.get("nudges") or 0) < 1:
            workers.orca_nudge(j, "Factory: you went quiet. Commit what works, continue with the card, and send worker_done when the card is done or the time budget is used.")
            con.execute("update jobs set nudges=coalesce(nudges,0)+1 where id=?", (j["id"],))
            con.commit()
        else:
            workers.orca_stop(j, "quiet twice")
            workers.orca_collect(j)
            workers.finish(con, j, "killed")


# ---------------------------------------------------------------- follow-ups
def tiers():
    return cfg()["tiers"]


def next_tier(ts, cur):
    """One tier up.  A fallback-only tier (Haiku) escalates to the first regular Claude tier and is never a target."""
    if ts[cur].get("fallback_only"):
        return next((i for i, t in enumerate(ts) if t["provider"] == "claude" and not t.get("fallback_only")), cur)
    return next((i for i in range(cur + 1, len(ts)) if not ts[i].get("fallback_only")), cur)


def model_for(con, tier):
    cool = kv_get(con, "cooldown", {})
    cands = [tier["model"]] + cfg().get("provider_fallback", {}).get(tier["model"], [])
    for m in cands:
        if cool.get(m, 0) < now():
            return m
    return None


def follow_ups(con):
    """rejected/conflict -> a fix job one tier up on the same branch; else park."""
    ts = tiers()
    claude_ok, _ = usage.claude_allowed(con)
    for j in jobs(con, "status in ('rejected','conflict')"):
        cur_tier = min(j["tier"], len(ts) - 1)
        if j["status"] == "conflict":
            nxt = cur_tier
        else:
            nxt = next_tier(ts, cur_tier)
            if ts[nxt]["provider"] == "claude" and not claude_ok:
                nxt = cur_tier
        kind = "fix" if j["status"] == "rejected" else "conflict"
        depth = len(jobs(con, "parent=?", (j["id"],)))
        chain = _chain_len(con, j)
        if chain >= 3:
            con.execute("update jobs set status='parked' where id=?", (j["id"],))
            con.commit()
            notify.send(f"Rama {j['branch']} aparcada: falló el gate 3 veces ({kind}). Revisión manual o del planificador.",
                        key=f"park-{j['branch']}", every_hours=48)
            continue
        if depth:
            continue
        child = dict(j, kind=kind, tier=nxt, parent=j["id"], error=j["note"] or "")
        con.execute("update jobs set status='superseded' where id=?", (j["id"],))
        con.commit()
        _queue_job(con, child, fresh=False)


def _chain_len(con, j):
    n = 0
    while j and j.get("parent"):
        n += 1
        r = jobs(con, "id=?", (j["parent"],))
        j = r[0] if r else None
    return n


# ---------------------------------------------------------------- dispatch
def free_slots(con):
    busy = {j["slot"] for j in jobs(con, "status='running'")}
    s = cfg()["slots"]
    out = {"opencode": [f"free{i}" for i in range(1, s["free"] + 1) if f"free{i}" not in busy],
           "claude": [f"claude{i}" for i in range(1, s["claude"] + 1) if f"claude{i}" not in busy]}
    fb = cfg().get("fallback", {})
    if fb.get("enabled") and free_down(con):
        # The free models are out: lend idle free slots to Claude jobs, up to max_claude_jobs in total.
        running = sum(1 for j in jobs(con, "status='running'") if j["provider"] == "claude")
        extra = max(0, fb.get("max_claude_jobs", 3) - running - len(out["claude"]))
        for _ in range(min(extra, len(out["opencode"]))):
            out["claude"].append(out["opencode"].pop())
    return out


_pending_launch = []


def _queue_job(con, job, fresh=True):
    _pending_launch.append((job, fresh))


def claude_tier_usable(con, t, claude_ok):
    return claude_ok and model_for(con, t) is not None


def free_tier():
    return next(((i, t) for i, t in enumerate(tiers()) if t["provider"] == "opencode"), (None, None))


def free_down(con):
    """True when every model of the free tier (with its fallbacks) is cooled down."""
    _, t = free_tier()
    return t is not None and model_for(con, t) is None


def is_complex(b, hist):
    """Sonnet instead of Haiku: big batch, a big function, or an earlier attempt that did not land."""
    c = cfg().get("fallback", {}).get("sonnet_if", {})
    big = max((f["size"] for f in b.funcs), default=0)
    return (b.bytes >= c.get("min_bytes", 4096) or big >= c.get("min_function_bytes", 1200)
            or len(hist) >= c.get("min_failed_attempts", 1))


def choose_tier(con, b, hist, claude_ok):
    ts = tiers()
    fb = cfg().get("fallback", {}).get("enabled", False)
    down = fb and free_down(con)
    simple = not is_complex(b, hist)
    order = list(range(len(ts)))
    if down and simple:                   # Haiku goes before the regular Claude tiers
        order.sort(key=lambda i: not ts[i].get("fallback_only"))
    for i in order:
        t = ts[i]
        if t.get("fallback_only") and not (down and simple):
            continue                      # Haiku only stands in for the free tier, on simple units
        if t["provider"] == "opencode" and model_for(con, t) is None:
            continue                      # every free model is cooled down or missing
        if t["provider"] == "claude" and not claude_tier_usable(con, t, claude_ok):
            continue
        used = sum(1 for h in hist if h["tier"] == i)
        if used >= t.get("attempts", 1):
            continue
        if t.get("only_if_hot") and b.cls != "hot":
            continue
        return i, t
    if down:
        # Claude is out too, or the Claude tiers are used up.  Park only when the free tier is spent as well.
        i, t = free_tier()
        if sum(1 for h in hist if h["tier"] == i) < t.get("attempts", 1) or not claude_ok:
            return WAIT, None
        return None, None
    # Claude is out of budget or cooled down: keep the unit moving on the free models
    if any(t["provider"] == "claude" and not t.get("fallback_only") and not claude_tier_usable(con, t, claude_ok) for t in ts):
        return free_tier()
    return None, None


def history(con, module, start, end):
    return [h for h in jobs(con, f"module=? and start<? and \"end\">? and status in {REAL_ATTEMPT}",
                            (module, end, start)) if h["kind"] == "decomp"]


def dispatch(con, dry=False):
    slots = free_slots(con)
    claude_ok, claude_why = (False, "no slot") if not slots["claude"] else usage.claude_allowed(con)
    launched = 0
    # 1. follow-up jobs first (they hold a branch)
    while _pending_launch:
        job, fresh = _pending_launch.pop(0)
        if tiers()[job["tier"]]["provider"] == "claude" and not claude_tier_usable(con, tiers()[job["tier"]], claude_ok):
            job["tier"], _ = free_tier()
        t = tiers()[job["tier"]]
        if not _start(con, job, t, slots, claude_ok, fresh, dry):
            con.execute("update jobs set status=? where id=?", ("rejected" if job["kind"] == "fix" else "conflict", job["parent"]))
            con.commit()
            break
        launched += 1
    # 2. queued tool tasks (Claude only, budget permitting)
    tasks = kv_get(con, "task_queue", [])
    while tasks and slots["claude"] and claude_ok:
        t = tasks[0]
        tier = next((i for i, x in enumerate(tiers()) if x["provider"] == "claude" and x["model"] == {"sonnet": "claude-sonnet-5-5", "opus": "claude-opus-5-5"}.get(t["model"], t["model"])), None)
        if tier is None:
            tasks.pop(0)
            continue
        job = {"kind": "task", "module": "task", "start": t["id"], "end": t["id"] + 1, "funcs": [],
               "bytes": 0, "cls": "task", "tier": tier, "subsystem": t["title"], "text": t["text"]}
        if not _start(con, job, tiers()[tier], slots, claude_ok, True, dry):
            break
        tasks.pop(0)
        launched += 1
    kv_set(con, "task_queue", tasks)
    if not slots["opencode"] and not slots["claude"]:
        return launched
    parked = set(kv_get(con, "parked", []))
    for b in workqueue.ranked(leases(con)):
        if not slots["opencode"] and not (slots["claude"] and claude_ok):
            break
        if b.key() in parked:
            continue
        hist = history(con, b.module, b.start, b.end)
        i, t = choose_tier(con, b, hist, claude_ok)
        if i == WAIT:
            continue
        if t is None:
            parked.add(b.key())
            kv_set(con, "parked", sorted(parked))
            continue
        pinned = None
        streak = model_streak(unit_streak(con, b.module, b.start, b.end)) if t["provider"] == "opencode" else []
        if streak:
            r = cfg().get("provider_retry", {})
            backoff = r.get("backoff_minutes", [2])
            wait = backoff[min(len(streak), len(backoff)) - 1] * 60
            if now() - streak[0]["ended"] < wait:
                continue                      # still backing off after the last provider failure
            if len(streak) <= r.get("max_retries", 3):
                pinned = streak[0]["model"]   # retry the same model
        job = {"kind": "decomp", "module": b.module, "start": b.start, "end": b.end,
               "funcs": b.funcs, "bytes": b.bytes, "cls": b.cls, "tier": i,
               "subsystem": b.subsystem,
               "history": [f"tier {h['tier']} {h['model']}: {h['status']}, {h['commits']} commits; {(h['note'] or '')[:160]}" for h in hist]}
        if _start(con, job, t, slots, claude_ok, True, dry, pinned=pinned):
            launched += 1
    if not claude_ok and slots["claude"]:
        kv_set(con, "claude_blocked", claude_why)
    return launched


def _start(con, job, t, slots, claude_ok, fresh, dry, pinned=None):
    prov = t["provider"]
    if prov == "claude" and not claude_ok:
        return False
    if not slots[prov]:
        return False
    cool = kv_get(con, "cooldown", {})
    if pinned and cool.get(pinned, 0) < now():
        model = pinned
    else:
        model = model_for(con, t)
    if not model:
        return False
    job.update(provider=prov, model=model, effort=t.get("effort"), tier_name=t["name"])
    if isinstance(job.get("funcs"), str):
        job["funcs"] = json.loads(job["funcs"])
    if dry:
        print(f"would start {job['kind']} {job['module']} 0x{job['start']:X} {job['bytes']} B {job['cls']} on {model}")
        slots[prov].pop(0)
        return True
    slot = slots[prov].pop(0)
    cur = con.execute(
        "insert into jobs (kind, slot, module, start, \"end\", funcs, bytes, cls, tier, provider, model, status, branch, parent, started)"
        " values (?,?,?,?,?,?,?,?,?,?,?, 'running', ?, ?, ?)",
        (job["kind"], slot, job["module"], job["start"], job["end"], json.dumps(job["funcs"]),
         job["bytes"], job["cls"], job["tier"], prov, model, job.get("branch"), job.get("parent"), now()))
    jid = cur.lastrowid
    if job.get("text"):
        con.execute("update jobs set note=? where id=?", (job["text"][:20000], jid))
    job["id"] = jid
    job["slot"] = slot
    job["branch"] = job.get("branch") or f"factory/j{jid}"
    con.execute("update jobs set branch=? where id=?", (job["branch"], jid))
    con.commit()
    try:
        workers.launch(con, job)
    except Exception as e:  # noqa: BLE001
        con.execute("update jobs set status='failed', note=?, ended=? where id=?", (str(e)[-800:], now(), jid))
        con.commit()
        log(f"j{jid} failed to launch: {e}")
        notify.send(f"No puedo lanzar workers: {str(e)[:200]}", key="launch-fail", every_hours=6)
        return False
    return True


# ---------------------------------------------------------------- integration
def maybe_integrate(con):
    c = cfg()["integrate"]
    ready = jobs(con, "status='done'")
    last = kv_get(con, "last_integrate", 0)
    running = kv_get(con, "integrate_pid")
    if running and workers.alive(running):
        return
    if len(ready) < c["min_ready_jobs"] or now() - last < 60 * c["every_minutes"]:
        return
    if integrating():
        return
    LOGS.mkdir(parents=True, exist_ok=True)
    if workers.in_orca() and integrate_in_terminal(con):
        kv_set(con, "last_integrate", now())
        log(f"integration started in the CNK integrate terminal ({len(ready)} ready jobs)")
        return
    out = open(LOGS / "integrate.log", "a")
    p = subprocess.Popen([sys.executable, str(Path(__file__).with_name("integrate.py"))],
                         cwd=MAIN_CHECKOUT, stdout=out, stderr=subprocess.STDOUT, start_new_session=True)
    kv_set(con, "integrate_pid", p.pid)
    kv_set(con, "last_integrate", now())
    log(f"integration started (pid {p.pid}, {len(ready)} ready jobs)")


def integrating():
    import fcntl
    with open(STATE / "integrate.lock", "a") as f:
        try:
            fcntl.flock(f, fcntl.LOCK_EX | fcntl.LOCK_NB)
        except OSError:
            return True
        fcntl.flock(f, fcntl.LOCK_UN)
    return False


def integrate_in_terminal(con):
    """Run the train in a visible Orca terminal of the main checkout (reused between runs)."""
    cmd = f"{sys.executable} {Path(__file__).with_name('integrate.py')} 2>&1 | tee -a {LOGS / 'integrate.log'}"
    h = kv_get(con, "integrate_terminal")
    if h:
        code, d = workers.orca("terminal", "send", "--terminal", h, "--text", cmd, "--enter")
        if code == 0 and d.get("ok"):
            return True
    code, d = workers.orca("terminal", "create", "--worktree", f"path:{MAIN_CHECKOUT}",
                           "--title", "CNK integrate", "--command", cmd)
    h = ((d.get("result") or {}).get("terminal") or {}).get("handle")
    if code or not h:
        log(f"integrate terminal failed: {json.dumps(d)[:300]}")
        return False
    kv_set(con, "integrate_terminal", h)
    return True


# ---------------------------------------------------------------- digest
def digest(con, force=False):
    today = time.strftime("%Y-%m-%d")
    if not force and (time.localtime().tm_hour < 21 or kv_get(con, "digest_day") == today):
        return
    day = now() - 86400
    rows = jobs(con, "ended>?", (day,))
    by = {}
    for r in rows:
        by.setdefault(r["status"], 0)
        by[r["status"]] += 1
    prog = [dict(r) for r in con.execute("select * from progress where t>? order by t", (day - 3600,))]
    delta = ""
    if len(prog) >= 2:
        delta = (f"matched {prog[0]['matched']:.2f}→{prog[-1]['matched']:.2f} %, "
                 f"total {prog[0]['equivalent']:.2f}→{prog[-1]['equivalent']:.2f} %")
    u = kv_get(con, "claude_usage", {})
    parked = len(kv_get(con, "parked", []))
    msg = (f"Resumen 24 h: {delta or 'sin integraciones'}. Trabajos: {json.dumps(by)}. "
           f"Claude: semana {u.get('seven_day', '?')} %, 5 h {u.get('five_hour', '?')} %. Rangos aparcados: {parked}.")
    notify.send(msg, key=f"digest-{today}", every_hours=20)
    kv_set(con, "digest_day", today)


def tick(con, dry=False):
    reap(con)
    follow_ups(con)
    if not dry:
        maybe_integrate(con)
    n = dispatch(con, dry)
    if not dry:
        digest(con)
    if not jobs(con, "status='running'"):
        idle_since = kv_get(con, "idle_since") or now()
        kv_set(con, "idle_since", idle_since)
        if now() - idle_since > 2 * 3600:
            notify.send("La fábrica lleva 2 h sin ningún worker activo (límites o fallo de lanzamiento).",
                        key="idle", every_hours=12)
    else:
        kv_set(con, "idle_since", None)
    return n


def run(dry=False, once=False):
    STATE.mkdir(parents=True, exist_ok=True)
    con = db()
    log("factory started" + (" (dry run)" if dry else ""))
    while True:
        try:
            tick(con, dry)
        except Exception as e:  # noqa: BLE001
            log(f"tick error: {e!r}")
            notify.send(f"Error en el bucle de la fábrica: {e!r}"[:300], key="tick-error", every_hours=6)
        if once or dry:
            return
        time.sleep(60)
