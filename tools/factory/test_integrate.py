"""Self-check of the integration gate: `python3 tools/factory/test_integrate.py`."""
import tempfile
from pathlib import Path

import automerge
import common
import integrate


def report(*units):
    return {"units": [
        {"name": n, "metadata": {"module_name": "main", "auto_generated": auto}, "measures": {"matched_data": str(data)},
         "functions": [{"name": f, "metadata": {"virtual_address": va}, "fuzzy_match_percent": pct} for f, va, pct in fs]}
        for n, auto, data, fs in units]}


old = report(("a", False, 8, [("round_80", "1", 100.0)]), ("b", False, 4, [("f", "2", 60.0)]), ("auto", True, 99, []))
merged = report(("ab", False, 12, [("round", "1", 100.0), ("f", "2", 60.0)]))
assert integrate.lost(old, merged) == []
worse = report(("ab", False, 8, [("round", "1", 99.0)]))
assert len(integrate.lost(old, worse)) == 3  # worse, gone, data
# a waiver covers a lower score, never a lost match nor a function that is gone
lower = report(("ab", False, 12, [("round", "1", 99.0), ("f", "2", 50.0)]))
assert len(integrate.lost(old, lower, {"f", "round_80"})) == 1
assert len(integrate.lost(old, worse, {"f"})) == 3
assert integrate.waivers("fix\n\nScore-drop: f wrong argument\nScore-drop: g\n") == {"f"}


def settle(bad, conflicts=(), clash=None):
    """Run settle() against a fake repo in which the gate fails while a `bad` branch is merged.
    `conflicts` never merge; `clash` maps a branch to the one it conflicts with while that is merged."""
    head, status = [], {}

    class Con:
        def execute(self, sql, args):
            status[args[1]] = sql.split("'")[1]

        def commit(self):
            pass

    def git(args, check=True):
        if args[0] == "reset":
            head[:] = args[-1]
        return list(head)

    def merge(branch):
        if branch in conflicts or (clash or {}).get(branch) in head:
            return False, "conflict"
        head.append(branch)
        return True, ""

    integrate.git, integrate.merge, integrate.log = git, merge, lambda m: None
    integrate.gate = lambda: (not set(head) & set(bad), "log")
    kept = integrate.settle(Con(), [{"id": i, "branch": i} for i in range(7)])
    assert [j["id"] for j in kept] == head
    return head, status


assert settle([]) == ([0, 1, 2, 3, 4, 5, 6], {})
assert settle([2, 5], [6]) == ([0, 1, 3, 4], {2: "rejected", 5: "rejected", 6: "conflict"})
# 6 clashes with 2, which the gate then throws out: 6 gets merged again instead of parked
assert settle([2], clash={6: 2}) == ([0, 1, 3, 4, 5, 6], {2: "rejected"})


def splits(*units):
    return automerge.format_splits("Sections:\n\t.text       type:code", dict(units))


def hand(start, end):
    return f"rel/rel_{start:x}.cpp", automerge.auto_block(start, end)[1]


auto = automerge.auto_block
# two workers carve different units out of the same auto/ block
base = splits(auto(0x1000, 0x1400))
ours = splits(hand(0x1000, 0x1100), auto(0x1100, 0x1400))
theirs = splits(auto(0x1000, 0x1300), hand(0x1300, 0x1400))
assert automerge.merge_splits(base, ours, theirs) == splits(hand(0x1000, 0x1100), auto(0x1100, 0x1300), hand(0x1300, 0x1400))
# together they use the whole block: no auto/ rest
assert automerge.merge_splits(base, ours, splits(auto(0x1000, 0x1100), hand(0x1100, 0x1400))) == splits(
    hand(0x1000, 0x1100), hand(0x1100, 0x1400))
# an auto/ unit named after another address keeps that name, from either side
kept = ("auto/rel_1100.cpp", auto(0x1200, 0x1400)[1])
for sides in ((splits(hand(0x1000, 0x1100), auto(0x1100, 0x1200), kept), splits(auto(0x1000, 0x1200), kept)),
              (splits(auto(0x1000, 0x1200), kept), splits(hand(0x1000, 0x1100), auto(0x1100, 0x1200), kept))):
    assert automerge.merge_splits(splits(auto(0x1000, 0x1200), kept), *sides) == splits(
        hand(0x1000, 0x1100), auto(0x1100, 0x1200), kept)
# the same bytes claimed twice, or a block dropped: leave it to a conflict job
assert automerge.merge_splits(base, ours, splits(hand(0x1080, 0x1200))) is None
assert automerge.merge_splits(base, ours, splits(("rel/rel_1000.cpp", auto(0x1000, 0x1200)[1]))) is None
assert automerge.merge_splits(splits(hand(0, 8), hand(8, 16)), splits(hand(0, 8)), splits(hand(0, 8), hand(8, 16))) is None


def conf(*units, tail="x = 1"):
    return "\n".join(["units = [", *(f'    {u},' for u in units), "]", tail]) + "\n"


a, b, c, d, z = (f'Equivalent("rel/rel_{n}.cpp")' for n in "abcdz")
# each side adds a unit and one also moved a line: all entries stay, each once
merged = automerge.merge_configure(conf(a, z), conf(a, b, z), conf(z, c, a))
assert sorted(automerge.entries(merged.split("\n"))) == [f"rel/rel_{n}.cpp" for n in "abcz"]
assert merged.startswith("units = [\n") and merged.endswith("]\nx = 1\n")
# one side deletes or promotes, the other adds
promoted = a.replace("Equivalent(", "Object(Matching, ")
merged = automerge.merge_configure(conf(a, b), conf(promoted), conf(a, b, c))
assert promoted in merged and b not in merged and c in merged and a not in merged
# the same entry changed both ways, or other lines changed on both sides: a conflict job
assert automerge.merge_configure(conf(a), conf(promoted), conf(a.replace(")", ", cflags=y)"))) is None
assert automerge.merge_configure(conf(a), conf(a, tail="x = 2"), conf(a, tail="x = 3")) is None


# code run from a worktree (`fac submit`) still updates the main checkout
with tempfile.TemporaryDirectory() as tmp:
    top, tree = Path(tmp) / "top", Path(tmp) / "tree"
    (top / ".git").mkdir(parents=True)
    tree.mkdir()
    (tree / ".git").write_text(f"gitdir: {top}/.git/worktrees/tree\n")
    assert common.main_checkout(top) == common.main_checkout(tree) == top


def dropped():
    """drop_branches() in a scratch repo: only merged branches that no job needs go."""
    import sqlite3
    import subprocess
    import tempfile
    from pathlib import Path

    with tempfile.TemporaryDirectory() as d:
        def git(args, check=True, cwd=f"{d}/work"):
            r = subprocess.run(["git", "-c", "user.name=t", "-c", "user.email=t@t", *args], cwd=cwd,
                               capture_output=True, text=True)
            assert not check or not r.returncode, r.stderr
            return r.stdout.strip()
        git(["init", "-q", "--bare", "-b", "main", "origin.git"], cwd=d)
        git(["clone", "-q", "origin.git", "work"], cwd=d)
        git(["checkout", "-q", "-B", "main"])
        git(["commit", "-q", "--allow-empty", "-m", "base"])
        for b in ("factory/j1", "factory/j2", "factory/j3", "fix-x", "session"):
            git(["branch", b])
        git(["checkout", "-q", "factory/j3"])
        git(["commit", "-q", "--allow-empty", "-m", "not in main"])
        git(["checkout", "-q", "--detach", "main"])
        git(["push", "-q", "origin", "main", "fix-x"])
        git(["worktree", "add", "-q", f"{d}/slot", "factory/j1"])
        con = sqlite3.connect(":memory:")
        con.execute("create table jobs (branch, status)")
        con.executemany("insert into jobs values (?,?)", [
            ("factory/j1", "integrated"), ("factory/j2", "running"), ("factory/j3", "failed"), ("fix-x", "integrated")])
        integrate.git, integrate.REPO, integrate.log = git, Path(d) / "work", lambda m: None
        integrate.git_push = lambda *a: (0, git(["push", "-q", "origin", *a]))
        integrate.workers.git = lambda args, cwd=f"{d}/work", check=True: git(args, check, cwd)
        integrate.drop_branches(con)
        return git(["for-each-ref", "--format=%(refname)"]).split()


def retried():
    """prepare_branch() on a branch a session holds: a copy; on one a slot holds: the slot is detached."""
    import subprocess
    import tempfile
    from pathlib import Path

    with tempfile.TemporaryDirectory() as d:
        def git(args, cwd=f"{d}/work", check=True):
            r = subprocess.run(["git", "-c", "user.name=t", "-c", "user.email=t@t", *args], cwd=cwd,
                               capture_output=True, text=True)
            assert not check or not r.returncode, r.stderr
            return r.stdout.strip()
        git(["init", "-q", "-b", "main", "work"], cwd=d)
        git(["commit", "-q", "--allow-empty", "-m", "base"])
        git(["worktree", "add", "-q", "-b", "held", f"{d}/session"])
        git(["worktree", "add", "-q", "-b", "factory/j1", f"{d}/slots/old"])
        git(["worktree", "add", "-q", "--detach", f"{d}/slots/new"])
        w = integrate.workers
        w.git, w.sh, w.log = git, lambda *a, **k: (0, ""), lambda m: None
        w.SLOTS_DIR, w.LEGACY_SLOTS = Path(d) / "slots", None
        new = f"{d}/slots/new"
        assert w.prepare_branch(new, "held", False, "factory/j9") == "factory/j9"
        assert git(["branch", "--show-current"], f"{d}/session") == "held"
        assert git(["rev-parse", "factory/j9"]) == git(["rev-parse", "held"])
        assert w.prepare_branch(new, "factory/j1", False, "factory/j10") == "factory/j1"
        assert git(["branch", "--show-current"], f"{d}/slots/old") == ""


retried()
assert dropped() == ["refs/heads/factory/j2", "refs/heads/factory/j3", "refs/heads/main", "refs/heads/session",
                     "refs/remotes/origin/main"]
print("ok")
