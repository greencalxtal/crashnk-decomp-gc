"""Self-check for diffcheck load timeouts: run `python3 tools/diffcheck/test_run.py`."""

import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import run  # noqa: E402


def killed(*args, **kwargs):
    raise subprocess.TimeoutExpired("qemu", 1, output=b"T 00000000 00000000\nE 00000000 0\nT 00000000 00000001\n")


run.subprocess.run = killed
lines, code = run.run_side("qemu", "world", "unit", 2, 1, 400)
trials = run.split_trials(lines)
assert code == "hang"
assert not run.complete(trials, 2)  # second trial cut
assert not run.complete(trials, 3)  # trial missing
assert run.complete({k: v for k, v in trials.items() if k[1] == 0}, 1)
print("diffcheck run self-check OK")
