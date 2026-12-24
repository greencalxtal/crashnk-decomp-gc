"""Self-check of the follow-up queue: `python3 tools/factory/test_daemon.py`."""
import os
import tempfile

os.environ["CNK_FACTORY_STATE"] = tempfile.mkdtemp()   # before common is imported: never the real jobs database

import daemon  # noqa: E402
import usage  # noqa: E402
from common import db  # noqa: E402

tiers = [{"name": n, "provider": "claude", "model": m} for n, m in (("haiku", "h"), ("sonnet", "s"), ("opus", "o"))]
daemon.cfg = lambda: {"tiers": tiers, "routing": {"ladder": ["haiku", "sonnet", "opus"]}}
usage.claude_allowed = lambda con: (True, None)
ancestors = {"factory/j886"}   # branches that `git merge-base --is-ancestor <b> origin/main` accepts
calls = []


def sh(cmd, cwd=None, **kw):
    calls.append(cmd)
    return (0 if cmd[-2] in ancestors else 1), ""


daemon.sh = sh

con = db()
con.execute("delete from jobs")
con.execute("insert into jobs (id, kind, module, start, \"end\", status, branch, tier, provider, model, note)"
            " values (1, 'decomp', 'rel', 0, 4, 'rejected', 'factory/j886', 0, 'claude', 'h', 'gate'),"
            "        (2, 'decomp', 'rel', 8, 12, 'rejected', 'factory/j900', 0, 'claude', 'h', 'gate')")
con.commit()
daemon._pending_launch.clear()
daemon.follow_ups(con)

status = {r[0]: r[1] for r in con.execute("select id, status from jobs")}
assert status == {1: "superseded", 2: "superseded"}, status
# merged: no child queued; unmerged: one fix job one tier up on the same branch
assert [(j["parent"], j["branch"], j["tier"], j["kind"]) for j, _ in daemon._pending_launch] == [(2, "factory/j900", 1, "fix")]
assert calls[0][:4] == ["git", "merge-base", "--is-ancestor", "factory/j886"] and calls[0][-1] == "origin/main"
print("ok")
