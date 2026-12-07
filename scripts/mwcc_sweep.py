#!/usr/bin/env python3
"""Sweep Metrowerks GC compiler versions against a function/region of the retail DOL.

Compiles a C seed with every compiler in build/compilers/GC and scores the
generated code word-by-word against the original bytes. Useful for identifying
the compiler version and validating flags.

Example:
    python3 scripts/mwcc_sweep.py --source tools/seeds/runtime_mem.c \
        --section .init --offset 0x100 --size 0x138

Notes:
- Run from the repo root; the toolchain must be in build/ (scripts/fetch_tools.sh).
- wibo cannot access paths outside the project directory, so temporary objects
  are written under build/f2/.
"""

import argparse
import os
import re
import subprocess
import sys
from pathlib import Path

DEFAULT_FLAGS = [
    "-O4,p", "-inline", "auto", "-fp", "hardware",
    "-Cpp_exceptions", "off", "-RTTI", "off", "-fp_contract", "on",
    "-str", "reuse", "-enum", "int", "-proc", "gekko",
    "-nodefaults", "-align", "powerpc", "-c",
]


def dol_section(dol: bytes, name: str):
    """(file offset, address, size) of a DOL section by name."""
    text_off = [int.from_bytes(dol[i:i + 4], "big") for i in range(0, 0x1C, 4)]
    text_addr = [int.from_bytes(dol[i:i + 4], "big") for i in range(0x48, 0x64, 4)]
    text_size = [int.from_bytes(dol[i:i + 4], "big") for i in range(0x90, 0xAC, 4)]
    data_off = [int.from_bytes(dol[i:i + 4], "big") for i in range(0x1C, 0x48, 4)]
    data_addr = [int.from_bytes(dol[i:i + 4], "big") for i in range(0x64, 0x90, 4)]
    data_size = [int.from_bytes(dol[i:i + 4], "big") for i in range(0xAC, 0xD8, 4)]
    sections = []
    for off, addr, size in zip(text_off + data_off, text_addr + data_addr, text_size + data_size):
        if size:
            sections.append((off, addr, size))
    if name == ".init":
        return sections[0]
    raise SystemExit(f"section {name} not mapped yet; add it here")


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--source", required=True)
    ap.add_argument("--dol", default="orig/GCNE7D/sys/main.dol")
    ap.add_argument("--section", default=".init")
    ap.add_argument("--offset", type=lambda s: int(s, 0), required=True,
                    help="offset within the DOL section")
    ap.add_argument("--size", type=lambda s: int(s, 0), required=True)
    ap.add_argument("--flags", default=" ".join(DEFAULT_FLAGS))
    args = ap.parse_args()

    root = Path(__file__).resolve().parent.parent
    os.chdir(root)
    if not Path(args.dol).is_file():
        print(f"missing {args.dol}; run scripts/extract_iso.py first", file=sys.stderr)
        return 2
    dol = Path(args.dol).read_bytes()
    off, _, _ = dol_section(dol, args.section)
    target = dol[off + args.offset:off + args.offset + args.size]

    outdir = Path("build") / "f2"
    outdir.mkdir(parents=True, exist_ok=True)
    flags = args.flags.split()
    rows = []
    for version in sorted(os.listdir("build/compilers/GC")):
        exe = Path("build/compilers/GC") / version / "mwcceppc.exe"
        if not exe.is_file():
            continue
        out = outdir / f"sweep_{version}.o"
        r = subprocess.run(["build/tools/wibo", str(exe), *flags, args.source, "-o", str(out)],
                           capture_output=True, text=True)
        if r.returncode != 0:
            rows.append((version, "compile-fail", 0, 0))
            continue
        data = out.read_bytes()
        info = subprocess.run(["build/tools/binutils/powerpc-eabi-readelf", "-S", str(out)],
                              capture_output=True, text=True).stdout
        m = re.search(r"\.init\s+PROGBITS\s+[0-9a-f]+\s+([0-9a-f]+)\s+([0-9a-f]+)", info)
        if not m:
            rows.append((version, "no .init", 0, 0))
            continue
        code = data[int(m.group(1), 16):][:int(m.group(2), 16)]
        words = sum(1 for i in range(0, min(len(code), len(target)), 4)
                    if code[i:i + 4] == target[i:i + 4])
        bytes_ok = sum(1 for a, b in zip(code, target) if a == b)
        rows.append((version, f"{words}/{len(target) // 4}", bytes_ok, len(code)))

    for version, score, bytes_ok, size in rows:
        print(f"{version:8} {score:>10}  bytes={bytes_ok:>4}  size={size:#x}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
