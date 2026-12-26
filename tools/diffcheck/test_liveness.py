"""Self-check for diffcheck liveness: run `python3 tools/diffcheck/test_liveness.py`."""

import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import liveness as lv  # noqa: E402


def asm(body):
    """body: {function: lines}; `.L_x` lines are labels"""
    out = []
    for name, lines in body.items():
        out.append(f".fn {name}, global")
        out += [x if x.startswith(".L_") else f"/* 00000000 00000000  00 00 00 00 */\t{x}" for x in lines]
        out.append(f".endfn {name}")
    return out


def load(lines):
    with tempfile.TemporaryDirectory() as d:
        path = Path(d) / "x.s"
        path.write_text("\n".join(lines) + "\n")
        funcs, tables = lv.parse_file(path)
    lv.resolve_switches(funcs, tables)
    return funcs


# a switch goes only to the targets of the table it loads (both entry formats),
# so a register read behind another switch's label is not live; no table: any label
for entry in (".rel sw, .L_a", "\t.4byte sw+0xC"):
    funcs = load([".obj jumptable_1, local", entry, ".endobj jumptable_1"] + asm({"sw": [
        "lis r3, jumptable_1@ha", "addi r3, r3, jumptable_1@l", "bctr", ".L_a", "blr", ".L_b", "stw r5, 0x0(r3)",
        "blr"]}))
    assert lv.solve(funcs, lv.R3)[0]["sw"] == 0
funcs = load(asm({"sw": ["bctr", ".L_a", "blr", ".L_b", "stw r5, 0x0(r4)", "blr"]}))
assert lv.solve(funcs, lv.R3)[0]["sw"] == 1 << 4 | 1 << 5

# f7 read without f1..f6, only loaded as a consumed temporary by the caller: no argument
F1, F7 = 1 << 33, 1 << 39
store = ["stfs f7, 0x0(r3)", "blr"]
temp = ["fmuls f7, f1, f1", "stfs f7, 0x0(r3)", "bl store", "blr"]
assert lv.solve(load(asm({"store": store, "caller": temp})), lv.R3)[0]["store"] == 1 << 3
# nor is it one of a wrapper that only forwards it
funcs = load(asm({"store": store, "mid": ["bl store", "blr"], "caller": temp[:2] + ["bl mid", "blr"]}))
live = lv.solve(funcs, lv.R3)[0]
assert not live["store"] & F7 and not live["mid"] & F7
# a caller that loads it for the call keeps it, also through a wrapper
load7 = ["lfs f7, 0x0(r4)", "bl mid", "blr"]
funcs = load(asm({"store": store, "mid": ["bl store", "blr"], "caller": load7}))
live = lv.solve(funcs, lv.R3)[0]
assert live["store"] & F7 and live["mid"] & F7
# a wrapper nobody calls directly (virtual) does not supply its callee's leftover
funcs = load(asm({"store": store, "mid": ["bl store", "blr"]}))
assert not lv.solve(funcs, lv.R3)[0]["mid"] & F7
# no direct caller, or no gap below it (a setter): kept
assert lv.solve(load(asm({"store": store})), lv.R3)[0]["store"] & F7
funcs = load(asm({"set": ["stfs f1, 0x0(r3)", "blr"], "caller": ["bl set", "blr"]}))
assert lv.solve(funcs, lv.R3)[0]["set"] & F1
# a variadic function stays recognisable
va = [f"stw r{r}, 0x0(r1)" for r in range(5, 11)] + [f"stfd f{f}, 0x0(r1)" for f in range(1, 9)] + ["blr"]
funcs = load(asm({"va": ["fmr f9, f1"] + va[::-1][1:] + ["blr"], "caller": ["bl va", "blr"]}))
assert lv.solve(funcs, lv.R3)[0]["va"] & lv.VARIADIC == lv.VARIADIC
print("diffcheck liveness self-check OK")
