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
print("diffcheck run self-check OK")
