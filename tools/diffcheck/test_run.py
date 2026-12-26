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
full_output, run.MAX_OUTPUT = run.MAX_OUTPUT, 1 << 16
with tempfile.TemporaryDirectory() as d:
    endless = Path(d) / "qemu"
    endless.write_text("#!/bin/sh\nexec yes 'X loop'\n")
    endless.chmod(0o755)
    lines, code = run.run_side(str(endless), "world", "unit", 2, 1, 400)
assert code == "hang"
assert sum(len(x) + 1 for x in lines) <= run.MAX_OUTPUT + 1
run.MAX_OUTPUT = full_output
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
# pointers inside data compare by what they point to, not by their per-layout bytes:
# our local string at 0x71000000 ("q\0") against retail's at a world address
L = run.image.LOCAL_BASE
table = (L + 8).to_bytes(4, "big") + (5).to_bytes(4, "big") + b"_name\0\0\0"
mine = run.Side(NS(syms=[], code_end=base, local_ro=[], unit_rw=[(L, L + 16, table)]), world, [])
theirs = (RO + 8).to_bytes(4, "big") + table[4:]
theirs_world = NS(syms=[], text=[], bss=[], rw=[(RO, RO + 16)], ro=[], read=lambda v, n: theirs[v - RO:v - RO + n])
assert mine.token(L) == run.Side(ro_img, theirs_world, []).token(RO) == "rw:str:_name,00000005"
# retail passing a constant that falls in our local data reads the same on our side
L = run.image.LOCAL_BASE
assert run.constants([("call", "f", "%08x" % (L + 1), "20000000", "str:a")]) == {L + 1}
ours = run.Side(NS(syms=[], code_end=base, local_ro=[(L, L + 8, b"C0\0\0abcd")], unit_rw=[]), world, [])
assert ours.token(L + 1) == "str:0"
ours.plain = {L + 1}
assert ours.token(L + 1) == "%08x" % (L + 1)
# a string longer than one 16-byte chunk is still the same string in rodata and data
long = b"a rather long diagnostic string\0"
long_world = NS(syms=[], text=[], bss=[], rw=[], ro=[(RO, RO + len(long))], read=lambda v, n: long[v - RO:v - RO + n])
long_img = NS(syms=[], code_end=base, local_ro=[], unit_rw=[(0x3000, 0x3000 + len(long), long)])
assert run.Side(long_img, long_world, []).token(0x3000) == run.Side(ro_img, long_world, []).token(RO)
# only trials in which retail alone faults are run again with lenient loads
a = {(0, 0): ["X segv"], (0, 1): ["X segv"], (0, 2): ["X trap"]}
assert run.retail_only_segv(a, {(0, 0): ["R"], (0, 1): ["X segv"], (0, 2): ["R"]}) == [(0, 0)]
# -v shows the events around the first difference
x = [("call", i) for i in range(100)]
(_, ta), (_, tb) = run.trace_window(x, x[:70] + [("return",)])
assert ta[0] == "... 60 equal events" and tb[-1] == ("return",) and x[70] in ta
# only whole out-parameter writers are emulated
assert run.image.out_writer((0x80040010, 0x90030000, 0x4E800020))  # lwz r0,16(r4); stw r0,0(r3)
assert run.image.out_writer((0x38000000, 0x90030000, 0x4E800020))  # li r0,0; stw r0,0(r3)
assert not run.image.out_writer((0x80630008, 0x4E800020))  # returns a value
assert not run.image.out_writer((0x90030000, 0x4E800020))  # r0 is the caller's
assert not run.image.out_writer((0x800D0010, 0x90030000, 0x4E800020))  # small data
# the harness itself, on hand-assembled functions (needs the toolchain and qemu)
if (run.ROOT / "build/compilers/GC/2.7/mwcceppc.exe").exists():
    run.build_harness()
    code, stub = run.image.CODE_BASE, run.image.CODE_BASE + 0x600

    def out_byte(at, pc):  # byte = 0; callee(&byte); return byte
        # r4 = -1 must not be written through (pointer + size wraps)
        return [0x9421FFE0, 0x7C0802A6, 0x90010024, 0x38000000, 0x90010008, 0x38610000 | at, 0x3880FFFF,
                0x48000001 | (stub - (pc + 28)), 0x88610000 | at, 0x80010024, 0x7C0803A6, 0x38210020, 0x4E800020]

    funcs = [[0x80600000, 0x4E800020],  # lwz r3,0(0); blr
             [0x3C807FFF, 0x7C8903A6, 0x42000000, 0x38600005, 0x4E800020],  # bdnz self
             [0x3C807FFF, 0x3484FFFF, 0x4082FFFC, 0x38600006, 0x4E800020]]  # addic. r4; bne
    funcs += [out_byte(8, code + 0x300), out_byte(9, code + 0x400)]
    getter, copy_to = code + 0x620, code + 0x500
    # callee(&local, &local2) copies local2[1] = 7 to local; return local
    funcs.append([0x9421FFE0, 0x7C0802A6, 0x90010024, 0x38000007, 0x90010014, 0x38610008, 0x38810010,
                  0x48000001 | (getter - (copy_to + 28)), 0x80610008, 0x80010024, 0x7C0803A6, 0x38210020,
                  0x4E800020])
    # for (;;) callee();
    funcs.append([0x48000001 | (stub - (code + 0x580)), 0x4BFFFFFC])
    blocks = []
    addrs = [code, code + 0x40, code + 0x80, code + 0x300, code + 0x400, copy_to, code + 0x580]
    for addr, w in zip(addrs, funcs):
        blocks.append((addr, 4 * len(w), 0, 0, struct.pack(">%dI" % len(w), *w)))
    image = run.image
    with tempfile.TemporaryDirectory() as d:
        image.write_image(Path(d) / "world.img")
        image.write_image(Path(d) / "u.img", maps=[(code, 0x1000, 7), (image.STACK_BASE, image.STACK_SIZE, 3)],
                          blocks=blocks, stubs=[(stub, 2, 3), (getter, 3, 3, (0x80040004, 0x90030000, 0x4E800020))],
                          funcs=addrs, code=[(code, 0x1000)],
                          params=(0, 0, image.STACK_TOP, image.HEAP_LO, image.HEAP_SLOTS))

        def returns(lenient):
            lines, _ = run.run_side(run.qemu_path(), Path(d) / "world.img", Path(d) / "u.img", 8, 7, 400, lenient)
            return {k: [x.split()[0] + " " + x.split()[1] for x in v if x[:1] in "RX"]
                    for k, v in run.split_trials(lines).items()}

        strict, lenient = returns(False), returns(True)
    assert strict[0, 0] == ["X segv"] and lenient[0, 0] == ["R 00000000"]
    assert strict[1, 0] == ["R 00000005"] and strict[2, 0] == ["R 00000006"]
    bytes_read = [strict[3, t] for t in range(8)]
    assert bytes_read == [strict[4, t] for t in range(8)] and bytes_read[0] != ["R 00000000"]
    assert strict[5, 0] == ["R 00000007"]  # the emulated getter
    assert strict[6, 0] == ["X loop"]  # ended by call count, not by CPU time
print("diffcheck run self-check OK")
