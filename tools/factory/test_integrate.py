"""Self-check of the integration gate: `python3 tools/factory/test_integrate.py`."""
import automerge
import integrate
import usage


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
assert usage.workers_that_fit(0, 2, 95, 0) == 0
assert usage.workers_that_fit(8, 2, 95, 0) == 8
assert usage.workers_that_fit(8, 60, 95, 3) == 2    # room for 5, 3 already running
assert usage.workers_that_fit(1, 90, 95, 1) == 0    # no room next to the running one
assert usage.workers_that_fit(8, 94, 95, 0) == 1    # nothing running: always at least one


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
# the same bytes claimed twice, or a block dropped: leave it to a conflict job
assert automerge.merge_splits(base, ours, splits(hand(0x1080, 0x1200))) is None
assert automerge.merge_splits(base, ours, splits(("rel/rel_1000.cpp", auto(0x1000, 0x1200)[1]))) is None
assert automerge.merge_splits(splits(hand(0, 8), hand(8, 16)), splits(hand(0, 8)), splits(hand(0, 8), hand(8, 16))) is None
print("ok")
