#!/usr/bin/env python3
"""Score a compiled C object against retail REL .text bytes.

REL variant of scripts/mwcc_sweep.py (DOL-only). Retail bytes come from
orig/GCNE7D/sys/main.rel; the REL .text section starts at file offset 0xFC
with address 0x0, so a REL address A lives at file offset 0xFC + A.

Usage:
    python3 scripts/mwcc_rel_sweep.py --source src/rel/evt_handlers.c \
        --offset 0xA25C0 --size 0x74 [--flags "..."] [--compiler 2.7]

Masks: R_PPC_REL24 -> 0xFC000003 (whole word); other reloc types -> the
containing instruction word's low 16 bits (0xFFFF0000).
"""
import argparse
import os
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent

DEFAULT_FLAGS = [
    "-O4,p", "-inline", "auto", "-fp", "hardware",
    "-Cpp_exceptions", "off", "-RTTI", "off", "-fp_contract", "on",
    "-str", "reuse", "-enum", "int", "-proc", "gekko",
    "-nodefaults", "-align", "powerpc", "-sdata", "0", "-sdata2", "0", "-c",
]

REL_TEXT_OFF = 0xFC


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--source", required=True)
    ap.add_argument("--rel", default="orig/GCNE7D/sys/main.rel")
    ap.add_argument("--offset", type=lambda s: int(s, 0), required=True,
                    help="REL .text address (file offset = 0xFC + this)")
    ap.add_argument("--size", type=lambda s: int(s, 0), required=True)
    ap.add_argument("--flags", default=" ".join(DEFAULT_FLAGS))
    ap.add_argument("--compiler", default="2.7")
    ap.add_argument("--out", default=None, help="keep the object at this path")
    args = ap.parse_args()

    rel = Path(args.rel).read_bytes()
    target = rel[REL_TEXT_OFF + args.offset:REL_TEXT_OFF + args.offset + args.size]

    outdir = Path(__file__).resolve().parent
    out = outdir / "rel_sweep.o"
    flags = args.flags.split()
    r = subprocess.run(
        ["build/tools/wibo",
         str(Path("build/compilers/GC") / args.compiler / "mwcceppc.exe"),
         *flags, args.source, "-o", str(out)],
        capture_output=True, text=True)
    if r.returncode != 0:
        print(r.stdout)
        print(r.stderr, file=sys.stderr)
        return f"compile-fail ({args.compiler})"
    if args.out:
        Path(args.out).write_bytes(out.read_bytes())

    data = out.read_bytes()
    info = subprocess.run(
        ["build/tools/binutils/powerpc-eabi-readelf", "-S", str(out)],
        capture_output=True, text=True).stdout
    m = re.search(r"\.text\s+PROGBITS\s+[0-9a-f]+\s+([0-9a-f]+)\s+([0-9a-f]+)",
                  info)
    if not m:
        return "no .text"
    code = data[int(m.group(1), 16):][:int(m.group(2), 16)]

    masks = {}
    relinfo = subprocess.run(
        ["build/tools/binutils/powerpc-eabi-readelf", "-r", str(out)],
        capture_output=True, text=True).stdout
    cur_section = None
    for line in relinfo.splitlines():
        sec = re.match(r"Relocation section '\.rela\.(\S+)'", line)
        if sec:
            cur_section = sec.group(1).lstrip(".")
            continue
        rm = re.match(r"([0-9a-f]{8})\s+[0-9a-f]+\s+(R_PPC_\S+)", line)
        if rm and cur_section == "text":
            rtype = rm.group(2)
            if rtype.endswith("REL24"):
                masks[int(rm.group(1), 16) & ~3] = 0xFC000003
            else:
                masks[int(rm.group(1), 16) & ~3] = 0xFFFF0000

    words = 0
    bad = []
    for i in range(0, min(len(code), len(target)), 4):
        mask = masks.get(i, 0xFFFFFFFF)
        if (int.from_bytes(code[i:i + 4], "big")
                ^ int.from_bytes(target[i:i + 4], "big")) & mask == 0:
            words += 1
        else:
            bad.append(i)
    bytes_ok = sum(1 for a, b in zip(code, target) if a == b)
    score = f"{words}/{len(target) // 4} words, {bytes_ok}/{len(target)} bytes, size {len(code):#x}"
    if bad:
        score += "  bad@"
        score += ",".join(f"{args.offset + b:#x}" for b in bad[:12])
        if len(bad) > 12:
            score += f",... (+{len(bad) - 12})"
    print(f"{args.compiler:>6}  {score}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
