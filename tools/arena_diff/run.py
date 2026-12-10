#!/usr/bin/env python3
"""Differential test of the arena allocator: retail code against our C.

    python3 configure.py && ninja
    python3 tools/arena_diff/run.py [--seeds N] [--ops N] [--only UNIT,...]

Links harness.cpp twice, once with the retail objects of
0x80010760..0x800194D0 and once with ours, runs both under qemu-ppc with the
same random operations and reports the first line where the traces differ.
--only links just the named units from our source and the rest from retail, to
pin a difference on one unit. Needs qemu-ppc (Debian: qemu-user) in PATH or
in $QEMU_PPC.
"""
import argparse
import os
import re
import shlex
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
HERE = Path(__file__).resolve().parent
OUT = ROOT / "build" / "arena_diff"
BINUTILS = ROOT / "build" / "tools" / "binutils"
LOW, HIGH = 0x80010760, 0x800194D0

CFLAGS = (
    "-nodefaults -proc gekko -align powerpc -enum int -fp hardware "
    "-Cpp_exceptions off -inline auto -maxerrors 3 -RTTI off -str reuse "
    "-O4 -sdata 0 -sdata2 0 -Iinclude -lang=c++"
)

# name: seed-independent harness arguments
# tag check report flags fixed reserve gap huge
SCENARIOS = {
    "plain": (8, 0, 0, 0, 0, 0, 0, 0),
    "checked": (8, 1, 1, 0, 0, 0, 0, 0),
    "paranoid": (8, 3, 3, 0, 0, 0, 0, 0),
    "fragmented": (8, 1, 1, 0, 0, 0, 3, 0),
    "huge": (8, 1, 1, 0, 0, 0, 0, 1),
    # tags of 64 and up make the retail code itself crash on free
    "max-tag": (62, 1, 1, 0, 0, 0, 0, 0),
    "fixed": (8, 1, 1, 0, 0x200000, 0, 0, 0),
    "reserve": (8, 1, 1, 0x40, 0, 0x300000, 0, 0),
    "no-bins": (8, 1, 1, 0x10, 0, 0, 0, 0),
}


def units():
    found, name = [], None
    for line in (ROOT / "config/GCNE7D/splits.txt").read_text().splitlines():
        if line and not line[0].isspace() and line.endswith(":"):
            name = line[:-1]
        match = re.match(r"\s+\.text\s+start:0x([0-9A-Fa-f]+)", line)
        if match and LOW <= int(match[1], 16) < HIGH:
            found.append(name.rsplit(".", 1)[0])
    return found


def run(command):
    result = subprocess.run(command, cwd=ROOT, capture_output=True, text=True)
    if result.returncode:
        sys.exit(f"{' '.join(map(str, command))}\n{result.stdout}{result.stderr}")


def link(label, objects):
    """objects: the arena objects of this build, in address order."""
    defines = []
    undefined = subprocess.check_output(
        [BINUTILS / "powerpc-eabi-nm", "-u", *objects], cwd=ROOT, text=True
    )
    # Some objects name an assert string or flag byte by its own address; the
    # harness only provides the base of each table.
    for symbol in sorted(set(re.findall(r"lbl_8[0-9A-F]{7}", undefined))):
        address = int(symbol[4:], 16)
        for base, size in ((0x801EEB98, 0x1200), (0x80232898, 0x100)):
            if base < address < base + size:
                defines.append(f"--defsym={symbol}=lbl_{base:08X}+{address - base:#x}")
    binary = OUT / label
    run([BINUTILS / "powerpc-eabi-ld", "-o", binary, "-e", "_start", *defines,
         OUT / "start.o", OUT / "harness.o", *objects])
    return binary


def trace(qemu, binary, arguments):
    try:
        result = subprocess.run(
            [qemu, binary, *map(str, arguments)], capture_output=True, text=True, timeout=600
        )
    except subprocess.TimeoutExpired as error:
        out = error.stdout or b""
        return out.decode().splitlines() + ["<timeout>"]
    lines = result.stdout.splitlines()
    if result.returncode:
        lines.append(f"<exit {result.returncode}>")
    return lines


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--seeds", type=int, default=3)
    parser.add_argument("--ops", type=int, default=2000)
    parser.add_argument("--hash-every", type=int, default=1)
    parser.add_argument("--only", default="", help="units taken from our source")
    parser.add_argument("--scenario", action="append", choices=SCENARIOS)
    options = parser.parse_args()

    qemu = os.environ.get("QEMU_PPC") or shutil.which("qemu-ppc")
    if not qemu:
        sys.exit("qemu-ppc not found: install qemu-user or set QEMU_PPC")

    names = units()
    ours = [ROOT / f"build/GCNE7D/src/{n}.o" for n in names]
    retail = [ROOT / f"build/GCNE7D/obj/{n}.o" for n in names]
    run(["ninja", *(str(p.relative_to(ROOT)) for p in ours)])

    OUT.mkdir(parents=True, exist_ok=True)
    run([ROOT / "build/tools/wibo", ROOT / "build/compilers/GC/2.7/mwcceppc.exe",
         *shlex.split(CFLAGS), "-c", HERE / "harness.cpp", "-o", OUT / "harness.o"])
    run([BINUTILS / "powerpc-eabi-as", "-mregnames", HERE / "start.s", "-o", OUT / "start.o"])

    if options.only:
        chosen = set(options.only.split(","))
        unknown = chosen - {n.split("/")[-1] for n in names}
        if unknown:
            sys.exit(f"unknown units: {', '.join(sorted(unknown))}")
        ours = [o if n.split("/")[-1] in chosen else r for n, o, r in zip(names, ours, retail)]
    reference = link("retail", retail)
    candidate = link("ours", ours)

    failures = 0
    for scenario in options.scenario or SCENARIOS:
        for seed in range(1, options.seeds + 1):
            arguments = [seed, options.ops, *SCENARIOS[scenario], options.hash_every]
            expected = trace(qemu, reference, arguments)
            actual = trace(qemu, candidate, arguments)
            label = f"{scenario:13} seed {seed}"
            if expected == actual:
                ending = expected[-1] if expected else "<nothing>"
                note = "" if ending == "done" else f"  (both stop: {ending})"
                print(f"same  {label}  {len(expected) // 2} operations{note}")
                continue
            failures += 1
            at = next(
                (i for i, (a, b) in enumerate(zip(expected, actual)) if a != b),
                min(len(expected), len(actual)),
            )
            print(f"DIFF  {label}  at trace line {at}")
            for line in expected[max(at - 3, 0):at]:
                print(f"        both    {line}")
            print(f"        retail  {expected[at] if at < len(expected) else '<end>'}")
            print(f"        ours    {actual[at] if at < len(actual) else '<end>'}")
    sys.exit(1 if failures else 0)


if __name__ == "__main__":
    main()
