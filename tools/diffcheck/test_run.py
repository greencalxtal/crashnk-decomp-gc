"""Self-check for diffcheck load timeouts and the output cap: run `python3 tools/diffcheck/test_run.py`."""

import struct
import subprocess
import sys
import tempfile
from pathlib import Path
from types import SimpleNamespace as NS

sys.path.insert(0, str(Path(__file__).resolve().parent))
import run  # noqa: E402


def killed(*args, **kwargs):
    kwargs["stdout"].write(b"T 00000000 00000000\nE 00000000 0\nT 00000000 00000001\n")
    raise subprocess.TimeoutExpired("qemu", 1)


real_run = run.subprocess.run
run.subprocess.run = killed
lines, code = run.run_side("qemu", "world", "unit", 2, 1, 400)
trials = run.split_trials(lines)
assert code == "hang"
assert not run.complete(trials, 2)  # second trial cut
assert not run.complete(trials, 3)  # trial missing
assert run.complete({k: v for k, v in trials.items() if k[1] == 0}, 1)
run.subprocess.run = real_run
run.MAX_OUTPUT = 1 << 16
with tempfile.TemporaryDirectory() as d:
    endless = Path(d) / "qemu"
    endless.write_text("#!/bin/sh\nexec yes 'X loop'\n")
    endless.chmod(0o755)
    lines, code = run.run_side(str(endless), "world", "unit", 2, 1, 400)
assert code == "hang"
assert sum(len(x) + 1 for x in lines) <= run.MAX_OUTPUT + 1
# auto units are keyed auto/...; the rel/ prefix maps there, hand rel/ units stay
assert run.unit_key("rel/auto/tu_004c14.cpp") == "auto/tu_004c14.cpp"
assert run.unit_key("auto/tu_004c14.cpp") == "auto/tu_004c14.cpp"
assert run.unit_key("rel/rel_20f50.cpp") == "rel/rel_20f50.cpp"
# the .cpp suffix is optional; unknown names are rejected instead of silently reading nothing
assert run.unit_key("cri/cri_801a8300") == "cri/cri_801a8300.cpp"
assert run.unit_key("rel/rel_20f50") == "rel/rel_20f50.cpp"
try:
    run.unit_key("cri/cri_nope")
    raise AssertionError("unknown unit accepted")
except SystemExit:
    pass
# REL auto units live in src/rel, so their declared return types are found
with tempfile.TemporaryDirectory() as d:
    real_root, run.ROOT = run.ROOT, Path(d)
    src = Path(d) / "src/rel/auto/tu_x.cpp"
    src.parent.mkdir(parents=True)
    src.write_text('extern "C" void fn_x(void* self) {\n}\n')
    assert run.declared_returns(run.source_path("auto/tu_x.cpp", True), ["fn_x"]) == {"fn_x": ()}
    # the engine's float typedefs return in f1, not r3
    src.write_text('extern "C" igF32 fn_x(void* self) {\n}\n')
    assert run.declared_returns(src, ["fn_x"]) == {"fn_x": ("f1",)}
    assert run.source_path("auto/tu_x.cpp", False) == Path(d) / "src/auto/tu_x.cpp"
    assert run.source_path("rel/rel_x.cpp", True) == Path(d) / "src/rel/rel_x.cpp"
    run.ROOT = real_root
# callees declared narrower than a word, as prototypes or definitions
with tempfile.TemporaryDirectory() as d:
    src = Path(d) / "x.cpp"
    src.write_text('u8 fn_a(u32 i);\nextern "C" s16 fn_b();\nu32 fn_c();\n    x = fn_d();\nbool fn_d() {\n}\n')
    assert run.narrow_returns(src, ["fn_a", "fn_b", "fn_c", "fn_d"]) == {"fn_a": 1, "fn_b": 4, "fn_d": 5}
# r3 passing into an indirect call is no evidence against our void / no-parameter declaration
lv = run.liveness
asm = {"term": [(0, 0, "icall", None, [])],
       "f": [(0, 0, "ret", None, [])],
       "pass": [(0, 0, "call", "f", []), (0, 0, "call", "term", []), (0, 0, "ret", None, [])],
       "reads": [(0, 0, "call", "g", []), (lv.R3, 0, "op", None, []), (0, 0, "ret", None, [])],
       "g": [(0, 0, "ret", None, [])]}
(args, used), (sargs, sused) = lv.solve(asm, lv.R3), lv.solve(asm, 0)
live = lv.Liveness({"args": args, "returns": used, "strict_args": sargs, "strict_returns": sused})
assert live.returns("f") == ("r3",) and live.args("term") == ({3}, set())
live.declared = {"f": (), "g": ()}
live.noargs = {"term"}
assert live.returns("f") == () and live.args("term") == (set(), set())
assert live.returns("g") == ("r3",)  # a direct read still exposes a wrong void
with tempfile.TemporaryDirectory() as d:
    src = Path(d) / "x.cpp"
    src.write_text('extern "C" void fn_a(void);\nvoid* fn_b() {\n}\nvoid fn_c(int x);\n    fn_d();\n')
    assert run.declared_noargs(src, ["fn_a", "fn_b", "fn_c", "fn_d"]) == {"fn_a", "fn_b"}
# a stop on both sides is discounted; on one side only it must not hide what follows
side = run.Side.__new__(run.Side)
run.parse_line = lambda side, line, *a: ("stop", line) if line in ("segv", "loop") else ("call", line)


def state(a, b):
    return run.compare_function("f", {(0, 0): a}, {(0, 0): b}, (), None, (side, side))[0]


assert state(["a", "segv"], ["a", "loop"]) == "same"
assert state(["a", "segv"], ["a", "b"]) == "different"
assert state(["a", "b"], ["a", "loop"]) == "different"
assert state(["segv"], ["a"]) == "different"
# paired singles in a same-object callee make the caller untestable
E = run.E
sec = NS(data=struct.pack(">4I", 0x48000001, 0x4E800020, 0x10000000, 0x4E800020),
         relocs=[NS(offset=0, type=E.R_PPC_REL24, sym=1, addend=0)])
syms = [NS(name=n, type=E.STT_FUNC, shndx=1, value=v, size=8, bind=1) for n, v in (("caller", 0), ("callee", 8))]
obj = NS(symbols=syms, sections=[None, sec])
assert run.callee_disallowed(obj, "caller", frozenset()) == "paired singles in callee callee"
assert run.callee_disallowed(obj, "callee", frozenset()) == "paired singles"
assert run.callee_disallowed(obj, "caller", frozenset({"callee"})) is None  # stubbed, never runs
# an ill stop is then soft: the events before it still compare
run.normalise = lambda side, lines, *_: (lines, [])
a, b = {(0, 0): [("call", "f"), ("stop", "ill")]}, {(0, 0): [("call", "f"), ("return",)]}
assert run.compare_function("caller", a, b, (), None, (None, None))[0] == "different"
assert run.compare_function("caller", a, b, (), None, (None, None), ("ill",))[0] == "same"
# a value inside our code that is not a function start reads the same on both layouts
base = run.image.CODE_BASE
img = NS(syms=[(base, 0x100, "f", "func")], code_end=base + 0x100, local_ro=[], unit_rw=[])
side = run.Side(img, NS(syms=[], text=[], bss=[], rw=[], ro=[]), [])
assert side.token(base) == "fn:f+0"
assert side.token(base + 0x40) == "%08x" % (base + 0x40)
# the same string is one token whether it sits in read-only or writable data
text = b"hello world\0\0\0\0"
RO = 0x80400000
world = NS(syms=[], text=[], bss=[], rw=[], ro=[(RO, RO + 16)], read=lambda v, n: text[v - RO:v - RO + n])
ro_img = NS(syms=[], code_end=base, local_ro=[], unit_rw=[])
rw_img = NS(syms=[], code_end=base, local_ro=[], unit_rw=[(0x1000, 0x1010, text)])
assert run.Side(ro_img, world, []).token(RO) == "str:hello world"
assert run.Side(rw_img, world, []).token(0x1000) == "str:hello world"
rw_world = NS(syms=[], text=[], bss=[], rw=[(RO, RO + 16)], ro=[], read=world.read)
assert run.Side(ro_img, rw_world, []).token(RO) == "str:hello world"
# non-string bytes keep their section tag
blob = bytes(range(1, 17))
rw_blob = NS(syms=[], code_end=base, local_ro=[], unit_rw=[(0x2000, 0x2010, blob)])
assert run.Side(rw_blob, world, []).token(0x2000) == "rw:" + blob[:8].hex()
print("diffcheck run self-check OK")
