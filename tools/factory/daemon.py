"""The factory loop: reap, watchdog, follow-ups, integrate, dispatch, digest."""
import itertools
import json
import subprocess
import sys
import time
from pathlib import Path

import notify
import usage
import workers
import workqueue
from common import LOGS, MAIN_CHECKOUT, STATE, cfg, db, kv_get, kv_set, log, now, sh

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
    for j in jobs(con, "status='running'"):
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


# ---------------------------------------------------------------- follow-ups
def tiers():
    return cfg()["tiers"]


def next_tier(ts, cur):
    """One step up the routing ladder (haiku -> sonnet -> opus).  A tier outside the ladder (the disabled free
    tier of old jobs) goes to the first ladder tier above Haiku."""
    ladder = cfg()["routing"]["ladder"]
    idx = {t["name"]: i for i, t in enumerate(ts)}
    name = ts[cur]["name"]
    pos = ladder.index(name) if name in ladder else 0
    above = [n for n in ladder[pos + 1:] if ts[idx[n]]["model"] != ts[cur]["model"]]   # same model, other effort: no step up
    return idx[above[0] if above else ladder[-1]]


def model_for(con, tier):
    cool = kv_get(con, "cooldown", {})
    cands = [tier["model"]] + cfg().get("provider_fallback", {}).get(tier["model"], [])
    for m in cands:
        if cool.get(m, 0) < now():
            return m
    return None


def in_main(branch):
    """The branch is already contained in origin/main: a fix or conflict job for it would be wasted."""
    return bool(branch) and sh(["git", "merge-base", "--is-ancestor", branch, "origin/main"], cwd=MAIN_CHECKOUT)[0] == 0


def follow_ups(con):
    """rejected/conflict -> a fix job one tier up on the same branch; else park."""
    ts = tiers()
    claude_ok, _ = usage.claude_allowed(con)
    for j in jobs(con, "status in ('rejected','conflict')"):
        if in_main(j["branch"]):
            con.execute("update jobs set status='superseded' where id=?", (j["id"],))
            con.commit()
            continue
        cur_tier = min(j["tier"], len(ts) - 1)
        if j["status"] == "conflict":
            nxt = next_tier(ts, cur_tier) if ts[cur_tier].get("disabled") else cur_tier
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
    return out


_pending_launch = []


def _queue_job(con, job, fresh=True):
    _pending_launch.append((job, fresh))


def route(b, hist):
    """Deterministic start tier for a batch: the first rule of routing.rules whose conditions all hold.
    Inputs: bytes, largest function, class, start address and the number of earlier real attempts on the range."""
    big = max((f["size"] for f in b.funcs), default=0)
    for r in cfg()["routing"]["rules"]:
        c = r.get("if", {})
        if (b.bytes >= c.get("min_bytes", 0) and big >= c.get("min_function_bytes", 0)
                and len(hist) >= c.get("min_attempts", 0) and c.get("cls", b.cls) == b.cls
                and b.key().split("-")[0] in c.get("starts", [b.key().split("-")[0]])):
            return r["tier"]
    return cfg()["routing"]["ladder"][0]


def claude_out_tier(con, hist):
    """The free tier flagged only_when_claude_out (SubQ Savant): used while Claude has no budget or is cooled down."""
    for i, t in enumerate(tiers()):
        if t.get("only_when_claude_out") and not t.get("disabled") and model_for(con, t) is not None \
                and sum(1 for h in hist if h["tier"] == i) < t.get("attempts", 1):
            return i, t
    return None, None


def choose_tier(con, b, hist, claude_ok):
    """Start at the routed tier and climb the ladder; a tier is skipped once its attempts are used up.
    Claude out of budget or cooled down (not merely busy) -> the free tier (only_when_claude_out), else WAIT (never park)."""
    ts = tiers()
    idx = {t["name"]: i for i, t in enumerate(ts)}
    ladder = cfg()["routing"]["ladder"]
    blocked = False
    for name in ladder[ladder.index(route(b, hist)):]:
        i, t = idx[name], ts[idx[name]]
        if t.get("disabled") or (t.get("only_if_hot") and b.cls != "hot"):
            continue
        if sum(1 for h in hist if h["tier"] == i) >= t.get("attempts", 1):
            continue
        if not claude_ok:
            blocked = True
            break
        if model_for(con, t) is None:
            blocked = True                # that model is cooled down (limit, model not found)
            continue
        return i, t
    if blocked:
        i, t = claude_out_tier(con, hist)
        return (i, t) if t else (WAIT, None)
    return None, None


def history(con, module, start, end):
    return [h for h in jobs(con, f"module=? and start<? and \"end\">? and status in {REAL_ATTEMPT}",
                            (module, end, start)) if h["kind"] == "decomp"]


def dispatch(con, dry=False, slots=None):
    slots = slots or free_slots(con)
    claude_ok, claude_why = usage.claude_allowed(con)   # budget only: a busy Claude slot is not "Claude out"
    launched = 0
    # 1. follow-up jobs first (they hold a branch)
    while _pending_launch:
        job, fresh = _pending_launch.pop(0)
        if tiers()[job["tier"]].get("disabled") or not slots[tiers()[job["tier"]]["provider"]]:
            job["tier"] = next_tier(tiers(), job["tier"])   # no slots for that provider (fac claim has no opencode)
        if tiers()[job["tier"]]["provider"] == "claude" and (not claude_ok or model_for(con, tiers()[job["tier"]]) is None):
            fi, ft = claude_out_tier(con, [])
            if ft:
                job["tier"] = fi
        t = tiers()[job["tier"]]
        if not _start(con, job, t, slots, claude_ok, fresh, dry):
            # back to rejected/conflict: a follow-up left in memory was lost on restart; the rest still get their turn
            con.execute("update jobs set status=? where id=?", ("rejected" if job["kind"] == "fix" else "conflict", job["parent"]))
            con.commit()
            continue
        launched += 1
    # 2. queued tool tasks (Claude only, budget permitting)
    tasks = kv_get(con, "task_queue", [])
    while tasks and slots["claude"] and claude_ok:
        t = tasks[0]
        tier = next((i for i, x in enumerate(tiers()) if x["provider"] == "claude" and x["model"] == {"sonnet": "claude-sonnet-5-6", "opus": "claude-opus-5-6"}.get(t["model"], t["model"])), None)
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
        if claude_ok and not slots["claude"]:
            break                         # Claude has budget but all its slots are busy: wait, never use the free tier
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
               "history": [f"tier {h['tier']} {h['model']}: {h['status']}, {h['commits']} commits; {(h['note'] or '')[:400]}" for h in hist]}
        if _start(con, job, t, slots, claude_ok, True, dry, pinned=pinned):
            launched += 1
    if not claude_ok:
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
    """Start the train when a job waits; a running one takes the new jobs itself."""
    ready = jobs(con, "status='done'")
    if not ready or integrating():
        return
    LOGS.mkdir(parents=True, exist_ok=True)
    out = open(LOGS / "integrate.log", "a")
    p = subprocess.Popen([sys.executable, str(Path(__file__).with_name("integrate.py"))],
                         cwd=MAIN_CHECKOUT, stdout=out, stderr=subprocess.STDOUT, start_new_session=True)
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
