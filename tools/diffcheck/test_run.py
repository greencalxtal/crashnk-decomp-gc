"""Self-check for diffcheck load timeouts and the output cap: run `python3 tools/diffcheck/test_run.py`."""

import subprocess
import sys
import tempfile
from pathlib import Path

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
    assert run.source_path("auto/tu_x.cpp", False) == Path(d) / "src/auto/tu_x.cpp"
    assert run.source_path("rel/rel_x.cpp", True) == Path(d) / "src/rel/rel_x.cpp"
    run.ROOT = real_root
# a stop on both sides is discounted; on one side only it must not hide what follows
side = run.Side.__new__(run.Side)
run.parse_line = lambda side, line, *a: ("stop", line) if line in ("segv", "loop") else ("call", line)


def state(a, b):
    return run.compare_function("f", {(0, 0): a}, {(0, 0): b}, (), None, (side, side))[0]


assert state(["a", "segv"], ["a", "loop"]) == "same"
assert state(["a", "segv"], ["a", "b"]) == "different"
assert state(["a", "b"], ["a", "loop"]) == "different"
assert state(["segv"], ["a"]) == "different"
print("diffcheck run self-check OK")
