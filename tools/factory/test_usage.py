"""Self-check of the budget gate, the routing and `fac next`: `python3 tools/factory/test_usage.py`."""
import contextlib
import importlib.machinery
import importlib.util
import io
import os
import tempfile
from pathlib import Path
from types import SimpleNamespace

os.environ["CNK_FACTORY_STATE"] = tempfile.mkdtemp()   # before common is imported: never the real jobs database

import daemon  # noqa: E402
import usage  # noqa: E402
import workers  # noqa: E402
from common import db, now  # noqa: E402

BUDGET = {"claude_weekly_cap_pct": 90, "claude_five_hour_cap_pct": 60, "paced": True, "probe_every_minutes": 5}


def allowed(five, seven, days_left, paced=True):
    usage.cfg = lambda: {"budget": dict(BUDGET, paced=paced)}
    usage.reading = lambda con: {"t": now(), "five_hour": five, "seven_day": seven, "seven_day_reset": now() + days_left * 86400}
    return usage.claude_allowed(None)[0]


assert allowed(59, 5, 6) and not allowed(60, 5, 6)
assert not allowed(10, 38, 6) and allowed(10, 38, 6, paced=False)   # day 1 of 7: two days' share, 26 %
assert allowed(10, 38, 4)

assert usage.workers_that_fit(0, 2, 60, 0) == 0
assert usage.workers_that_fit(4, 50, 60, 0) == 4
assert usage.workers_that_fit(4, 55, 60, 1) == 1
assert usage.workers_that_fit(4, 59, 60, 0) == 1 and usage.workers_that_fit(4, 59, 60, 1) == 0

# routing: a listed start goes to its tier, its retry to Sonnet, then Opus
tiers = [{"name": n, "provider": "claude", "model": m} for n, m in
         (("haiku", "h"), ("haiku-high", "h"), ("sonnet", "s"), ("opus", "o"))]
daemon.cfg = lambda: {"tiers": tiers, "routing": {
    "ladder": ["haiku", "haiku-high", "sonnet", "opus"],
    "rules": [{"tier": "sonnet", "if": {"min_attempts": 1}}, {"tier": "haiku-high", "if": {"starts": ["rel:10"]}},
              {"tier": "sonnet", "if": {}}]}}
daemon.model_for = lambda con, t: t["model"]


def batch(key):
    return SimpleNamespace(bytes=100, funcs=[{"size": 100}], cls="cold", key=lambda: key)


def chosen(key, *tried):
    return daemon.choose_tier(None, batch(key), [{"tier": t} for t in tried], True)[1]["name"]


assert chosen("rel:10-20") == "haiku-high" and chosen("rel:100-200") == "sonnet"
assert chosen("rel:10-20", 1) == "sonnet" and chosen("rel:10-20", 1, 2) == "opus"
assert [daemon.next_tier(tiers, i) for i in range(4)] == [2, 2, 3, 3]

# fac next closes the job, then claims exactly one
loader = importlib.machinery.SourceFileLoader("fac", str(Path(__file__).with_name("fac")))
fac = importlib.util.module_from_spec(importlib.util.spec_from_loader("fac", loader))
loader.exec_module(fac)
con = db()
con.execute('insert into jobs (id, kind, module, start, "end", status) values (7, \'decomp\', \'rel\', 0, 4, \'running\')')
con.commit()


def finish(con, job, hint, note):
    con.execute("update jobs set status='done', commits=2, note=? where id=?", (hint, job["id"]))
    con.commit()
    return "done"


workers.finish = finish
daemon.maybe_integrate = lambda con: None   # `done` would start a real train in the background
claimed = []
fac.cmd_claim = lambda a: claimed.append(a.n)
with contextlib.redirect_stdout(io.StringIO()) as out:
    fac.cmd_next(SimpleNamespace(job=7, cut=False, note=[]))
assert claimed == [1] and "j7: 2 commits. exited" in out.getvalue() and "integration: 1" in out.getvalue()
print("ok")
