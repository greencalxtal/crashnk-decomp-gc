#!/usr/bin/env python3
"""Stop a hunt, bisection or run and everything it started.

    tools/runtest/stop.py /var/tmp/cnk-rv/hunt14

Every process of this user whose command line mentions the directory (the
`--out` of hunt.py/unit_bisect.py/run.py, which is also in Dolphin's `-u`
user directory) gets SIGTERM, children before parents, then SIGKILL if it
is still there after a few seconds. The Xvfb a run started does not name
the directory: it is found as the X server whose display a stopped Dolphin
used (`DISPLAY` in its environment). This process and its ancestors are
never signalled, so a shell whose own command line holds the path is safe.
"""

import os
import signal
import sys
import time
from pathlib import Path


def procs():
    out = {}
    for d in Path("/proc").iterdir():
        if not d.name.isdigit():
            continue
        try:
            if d.stat().st_uid != os.getuid():
                continue
            args = (d / "cmdline").read_bytes().split(b"\0")
            stat = (d / "stat").read_text()
            ppid = int(stat.rsplit(")", 1)[1].split()[1])
            env = (d / "environ").read_bytes().split(b"\0")
        except OSError:
            continue
        out[int(d.name)] = (ppid, [a.decode(errors="replace") for a in args if a],
                            [e.decode(errors="replace") for e in env])
    return out


def ancestors(table, pid):
    seen = set()
    while pid in table and pid not in seen:
        seen.add(pid)
        pid = table[pid][0]
    return seen


def main():
    if len(sys.argv) != 2:
        raise SystemExit(__doc__)
    target = os.path.realpath(sys.argv[1])
    table = procs()
    keep = ancestors(table, os.getpid())
    hit = {p for p, (_, args, _) in table.items()
           if p not in keep and any(target in a for a in args)}
    displays = set()
    for p in hit:
        for e in table[p][2]:
            if e.startswith("DISPLAY=") and any("dolphin" in a for a in table[p][1]):
                displays.add(e[len("DISPLAY="):])
    for p, (_, args, _) in table.items():
        if p not in keep and args and args[0].endswith("Xvfb") and len(args) > 1 \
                and args[1] in displays:
            hit.add(p)

    def depth(p):
        return len(ancestors(table, p))

    order = sorted(hit, key=depth, reverse=True)
    for p in order:
        print("stop %d %s" % (p, " ".join(table[p][1])[:100]))
        try:
            os.kill(p, signal.SIGTERM)
        except OSError:
            pass
    deadline = time.time() + 8
    while time.time() < deadline and any(Path("/proc/%d" % p).exists() for p in order):
        time.sleep(0.5)
    for p in order:
        try:
            os.kill(p, signal.SIGKILL)
            print("killed %d" % p)
        except OSError:
            pass


if __name__ == "__main__":
    main()
