"""Claude plan budget: read the real 5-hour / 7-day utilisation and pace the week.

Every headless Claude run with --output-format stream-json emits a
`rate_limit_event` whose `unifiedWindows` carry `utilization` (0..1) and
`resetsAt` for `five_hour` and `seven_day`.  Worker runs feed it; when the
reading is stale a tiny Haiku probe refreshes it.
"""
import json
import subprocess

from common import MAIN_CHECKOUT, cfg, db, kv_get, kv_set, log, now

WEEK = 7 * 86400
LEAN = ["--setting-sources", "project", "--strict-mcp-config",
        "--mcp-config", '{"mcpServers":{}}']


def update_from_line(con, line):
    try:
        d = json.loads(line)
    except ValueError:
        return False
    if d.get("type") != "rate_limit_event":
        return False
    w = d.get("rate_limit_info", {}).get("unifiedWindows", {})
    reading = {"t": now()}
    for k in ("five_hour", "seven_day"):
        if k in w:
            reading[k] = round(100 * float(w[k].get("utilization", 0)), 1)
            reading[k + "_reset"] = int(w[k].get("resetsAt", 0))
    kv_set(con, "claude_usage", reading)
    return True


def probe(con):
    cmd = ["claude", "-p", "--model", "haiku", *LEAN, "--output-format", "stream-json",
           "--verbose", "Reply with the single word ok."]
    try:
        p = subprocess.run(cmd, cwd=MAIN_CHECKOUT, stdin=subprocess.DEVNULL,
                           capture_output=True, text=True, timeout=180)
    except subprocess.TimeoutExpired:
        log("usage probe timed out")
        return None
    for line in p.stdout.splitlines():
        update_from_line(con, line)
    return kv_get(con, "claude_usage")


def reading(con, fresh=False):
    r = kv_get(con, "claude_usage")
    stale = not r or now() - r["t"] > 60 * cfg()["budget"]["probe_every_minutes"]
    if fresh or stale:
        r = probe(con) or r
    return r


def claude_allowed(con):
    """(allowed, reason).  The weekly cap is paced over the week, with one day of slack."""
    b = cfg()["budget"]
    r = reading(con)
    if not r or "seven_day" not in r:
        return False, "no usage reading"
    if now() - r["t"] > 3 * 60 * b["probe_every_minutes"]:
        # the probe failed (e.g. CLI login expired): do not spend on a stale figure
        return False, f"usage reading {(now() - r['t']) // 3600} h old (probe failing)"
    if r.get("five_hour", 0) >= b["claude_five_hour_cap_pct"]:
        return False, f"5h window at {r['five_hour']}%"
    remaining = max(0, r.get("seven_day_reset", now() + WEEK) - now())
    elapsed = min(1.0, max(0.0, (WEEK - remaining) / WEEK))
    budget = b["claude_weekly_cap_pct"] * (min(1.0, elapsed + 1 / 7) if b.get("paced", True) else 1.0)
    if r["seven_day"] >= budget:
        return False, f"week at {r['seven_day']}% (budget {budget:.0f}%)"
    return True, f"week {r['seven_day']}% of paced {budget:.0f}%, 5h {r.get('five_hour')}%"


def workers_that_fit(want, used_pct, cap_pct, running):
    """How many of `want` new workers fit in the 5 h window next to the running ones (at least one if none run)."""
    # shortcut: 2 % of the 5h window per worker (~1.2 % measured 2026-12-23, Opus costs more); recheck if workers get bigger
    fit = int((cap_pct - used_pct) // 2) - running
    return min(want, max(0 if running else 1, fit))


if __name__ == "__main__":
    con = db()
    print(reading(con, fresh=True))
    print(claude_allowed(con))
