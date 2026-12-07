#!/usr/bin/env python3
"""Compile the release objects of a doldecomp SDK repo (dolsdk2001/dolsdk2004).

The repos' Makefiles invoke mwcc through wine/wibo and (for dolsdk2004) a
sjiswrap prefix that is not available here.  Rather than fighting make in real
execution mode, we ask `make -n` for the compile commands and execute them
ourselves.  Per-file flag exceptions encoded in the Makefiles are therefore
honoured automatically.

Usage:
    python3 scripts/sdk_compile_sdkrepos.py /tmp/opencode/sdkwork/dolsdk2004 [JOBS]

Env:
    WINE        wibo binary path (default: build/tools/wibo in this repo)
    MWCC_DIR    mwcc_compiler dir to link as <repo>/mwcc_compiler/GC
                (default: build/compilers/GC in this repo)
    PATH        must contain the powerpc-eabi binutils (toolchain detection)

Output: <repo>/build/release/src/**/*.o (in place, like a normal build).
"""
import os
import re
import shlex
import subprocess
import sys
import concurrent.futures

REPO = os.path.abspath(sys.argv[1]) if len(sys.argv) > 1 else None
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
WINE = os.environ.get("WINE", os.path.join(ROOT, "build/tools/wibo"))
MWCC_DIR = os.environ.get("MWCC_DIR", os.path.join(ROOT, "build/compilers/GC"))
BINUTILS = os.path.join(ROOT, "build/tools/binutils")
JOBS = int(sys.argv[2]) if len(sys.argv) > 2 else 8

env = dict(os.environ)
env["WINE"] = WINE
env["PATH"] = BINUTILS + os.pathsep + env["PATH"]


def list_sources(repo):
    out = []
    for dirpath, _dirs, files in os.walk(os.path.join(repo, "src")):
        for f in files:
            if f.endswith(".c"):
                src = os.path.relpath(os.path.join(dirpath, f), repo)
                obj = "build/release/" + src[:-1] + "o"
                out.append((src, obj))
    return sorted(out)


def main():
    if REPO is None:
        print(__doc__)
        return 1
    gc_link = os.path.join(REPO, "mwcc_compiler/GC")
    if not os.path.exists(gc_link):
        os.symlink(MWCC_DIR, gc_link)
        print(f"linked {gc_link} -> {MWCC_DIR}")

    sources = list_sources(REPO)
    print(f"{len(sources)} C sources in {REPO}/src")

    # Ask make once (in chunks) for the compile commands.
    cmds = {}
    CHUNK = 100
    for i in range(0, len(sources), CHUNK):
        chunk = [o for _s, o in sources[i:i + CHUNK]]
        p = subprocess.run(
            ["make", "-n", "-B", "SJISWRAP=",
             *(["SDK_REVISION=" + os.environ["SDK_REVISION"]]
               if "SDK_REVISION" in os.environ else []), *chunk],
            cwd=REPO, env=env, capture_output=True, text=True)
        if p.returncode != 0:
            print(p.stderr[-2000:])
            return 1
        for line in p.stdout.splitlines():
            if " -c " not in line or "mwcceppc" not in line:
                continue
            m = re.search(r"-o (\S+)\s*$", line)
            if not m:
                continue
            cmds[m.group(1)] = line
    print(f"{len(cmds)} compile commands from make -n")

    done = 0
    failed = []

    def run(item):
        src, obj = item
        if obj not in cmds:
            if os.path.exists(os.path.join(REPO, obj)):
                return (src, None)  # already built, nothing to do
            return (src, "no-cmd")
        try:
            p = subprocess.run(cmds[obj], cwd=REPO, env=env, shell=True,
                               capture_output=True, text=True, timeout=120)
        except subprocess.TimeoutExpired:
            return (src, "timeout")
        if p.returncode != 0:
            return (src, p.stderr.strip().splitlines()[-1] if p.stderr.strip() else "fail")
        return (src, None)

    with concurrent.futures.ThreadPoolExecutor(JOBS) as ex:
        for src, err in ex.map(run, sources):
            if err:
                failed.append((src, err))
            else:
                done += 1
    print(f"compiled {done}, failed {len(failed)}")
    for src, err in failed[:40]:
        print(f"  FAIL {src}: {err}")
    return 0 if not failed else 2


if __name__ == "__main__":
    sys.exit(main())
