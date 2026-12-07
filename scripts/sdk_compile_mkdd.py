#!/usr/bin/env python3
"""Compile mkdd's libs/dolphin SDK objects with their pinned mwcc + flags.

Reads the flags from mkdd's configure.py config object (runpy, no build
generation) and executes mwcc via wibo directly.

Usage:
    python3 scripts/sdk_compile_mkdd.py /tmp/opencode/sdkwork/mkdd [JOBS] [version]

Env:
    WINE        wibo binary (default: build/tools/wibo)
    CC_DIR      compilers dir (default: build/compilers/GC)
"""
import os
import subprocess
import sys
import concurrent.futures

REPO = os.path.abspath(sys.argv[1]) if len(sys.argv) > 1 else None
VERSION = sys.argv[3] if len(sys.argv) > 3 else "Release_eu"
JOBS = int(sys.argv[2]) if len(sys.argv) > 2 else 8
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
WINE = os.environ.get("WINE", os.path.join(ROOT, "build/tools/wibo"))
CC_DIR = os.environ.get("CC_DIR", os.path.join(ROOT, "build/compilers"))


def main():
    if REPO is None:
        print(__doc__)
        return 1
    sys.argv_backup = sys.argv[:]

    import runpy

    sys.path.insert(0, REPO)
    sys.argv = ["configure.py", "configure", "-v", VERSION]
    g = runpy.run_path(os.path.join(REPO, "configure.py"), run_name="not_main")
    config = g["config"]
    objects = config.objects()
    jobs = []
    for obj in objects.values():
        src = str(obj.src_path)
        if not src.startswith("libs/dolphin"):
            continue
        if not os.path.exists(os.path.join(REPO, src)):
            continue
        opts = obj.options
        cflags = list(opts["cflags"] or []) + list(opts["extra_cflags"] or [])
        if not any(f.startswith("-lang") for f in cflags):
            cflags.insert(0, "-lang=c")
        mw = opts["mw_version"]
        # obj.src_obj_path is build/<ver>/src/<name>.o
        out = str(obj.src_obj_path)
        out_abs = os.path.join(REPO, out)
        os.makedirs(os.path.dirname(out_abs), exist_ok=True)
        # mkdd stores flags as space-joined strings ("fp hardware"); split
        # them back into argv (shlex keeps -pragma values intact)
        import shlex
        argv_flags = shlex.split(" ".join(cflags))
        cmd = [WINE, os.path.join(CC_DIR, mw, "mwcceppc.exe"), *argv_flags,
               "-c", os.path.join(REPO, src), "-o", out_abs]
        jobs.append((src, cmd, out_abs))

    print(f"{len(jobs)} dolphin objects to compile")
    os.chdir(REPO)  # relative -i include paths resolve from the repo root
    env = dict(os.environ)

    def run(item):
        src, cmd, out = item
        try:
            p = subprocess.run(cmd, env=env, capture_output=True, text=True,
                               timeout=120)
        except subprocess.TimeoutExpired:
            return (src, "timeout")
        if p.returncode != 0:
            msg = (p.stderr or p.stdout).strip().splitlines()
            return (src, msg[-1] if msg else f"rc={p.returncode}")
        if not os.path.exists(out):
            return (src, "no output")
        return (src, None)

    done = 0
    failed = []
    with concurrent.futures.ThreadPoolExecutor(JOBS) as ex:
        for src, err in ex.map(run, jobs):
            if err:
                failed.append((src, err))
            else:
                done += 1
    print(f"compiled {done}, failed {len(failed)}")
    for src, err in failed[:30]:
        print(f"  FAIL {src}: {err}")
    return 0 if not failed else 2


if __name__ == "__main__":
    sys.exit(main())
