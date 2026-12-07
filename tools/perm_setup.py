#!/usr/bin/env python3
"""Build a decomp-permuter input directory from a retail DOL region.

The permuter (https://github.com/simonlindholm/decomp-permuter) needs, per
function:

    <dir>/base.c      C source containing only the function
    <dir>/target.o    object whose disassembly is the target
    <dir>/compile.sh  "$1" = input .c, "$3" = output .o (invoked as `compile.sh in.c -o out.o`)
    <dir>/settings.toml

There are no original objects for GCNE7D, so `target.o` is rebuilt by
disassembling the retail bytes and re-assembling them with `powerpc-eabi-as`.
Retail immediates that came from a relocation at link time (globals via
`lis`/`@ha`/`@l`, calls, `.sdata2` float constants) are turned back into
symbolic form using `config/GCNE7D/symbols.txt`, so the permuter sees the same
`@ha`/`@l`/`REL24` annotation the compiler emits for the candidate object.

Example (fn_801A60C0, .text:0x801A60C0, 0x64 bytes):

    python3 tools/perm_setup.py --name fn_801A60C0 --va 0x801A60C0 --size 0x64 \
        --base tools/seeds/fn_801A60C0_stackfwd.c \
        --out /tmp/opencode/perm/fn_801A60C0

Then:

    cd <permuter>; PATH=<repo>/build/tools/binutils:$PATH \\
        python3 permuter.py /tmp/opencode/perm/fn_801A60C0 -j 8

Notes:
- `--base` is copied verbatim; it must contain *only* the target function
  (decomp-permuter diffs the whole .text of the object).
- Compiler/flags default to the engine flags from docs/TOOLCHAIN.md with
  GC/2.7; `-sdata 0 -sdata2 0` are always added because engine units need them.
- Nothing is written outside `--out`, and no game bytes are stored there: only
  the target disassembly and the assembled object.
"""

import argparse
import os
import re
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent

DEFAULT_FLAGS = (
    "-O4,p -inline auto -fp hardware -Cpp_exceptions off -RTTI off "
    "-fp_contract on -str reuse -enum int -proc gekko -nodefaults "
    "-align powerpc -sdata 0 -sdata2 0 -c"
).split()

BRANCH_MNEMONICS = {
    "b", "bl", "ba", "bla", "bc", "bcl", "bca", "bcla",
    "beq", "bne", "blt", "bgt", "ble", "bge", "beq+", "bne+", "beq-", "bne-",
    "blt+", "bgt+", "ble+", "bge+", "blt-", "bgt-", "ble-", "bge-",
    "bdnz", "bdnz+", "bdnz-", "bdz", "bdz+", "bdz-",
}

LOGICAL_BRANCHES = {  # opcode 19: BO,BI,target
    "bclr", "bclrl", "bcctr", "bcctrl",
}

# d-form loads/stores: "rD,off(rA)" (offset is the first part of operand 2)
DFORM = {
    "lwz", "lwzu", "lwzx", "lbz", "lbzu", "lbzx", "lhz", "lhzu", "lhzx",
    "lha", "lhau", "lhax", "lmw", "stw", "stwu", "stwux", "stbx", "sth",
    "sthu", "sthx", "stfs", "stfsu", "stfd", "stfdu", "lfs", "lfsu", "lfd",
    "lfdu", "lfsx", "lfdx", "stwx", "psq_l", "psq_st",
}


def load_symbols(path, sections):
    """name -> VA for symbols in the given DOL sections."""
    syms = {}
    if not path:
        return syms
    pat = re.compile(r"^(\S+)\s*=\s*(\.\w+):(0x[0-9a-fA-F]+);")
    for line in Path(path).read_text().splitlines():
        m = pat.match(line)
        if not m:
            continue
        name, section, va = m.groups()
        if sections and section not in sections:
            continue
        syms.setdefault(int(va, 16), name)
    return syms


def dol_section(dol, name):
    """(file offset, address, size) of a DOL section by name."""
    names = [
        ".init", ".text", None, None, None, None, None,
        "extab", "extabindex", ".ctors", ".dtors", ".rodata", ".data",
        ".bss", ".sdata", ".sbss", ".sdata2", ".bss2",
    ]
    text_off = [int.from_bytes(dol[i:i + 4], "big") for i in range(0, 0x1C, 4)]
    text_addr = [int.from_bytes(dol[i:i + 4], "big") for i in range(0x48, 0x64, 4)]
    text_size = [int.from_bytes(dol[i:i + 4], "big") for i in range(0x90, 0xAC, 4)]
    data_off = [int.from_bytes(dol[i:i + 4], "big") for i in range(0x1C, 0x48, 4)]
    data_addr = [int.from_bytes(dol[i:i + 4], "big") for i in range(0x64, 0x90, 4)]
    data_size = [int.from_bytes(dol[i:i + 4], "big") for i in range(0xAC, 0xD8, 4)]
    secs = list(zip(names, text_off + data_off, text_addr + data_addr,
                    text_size + data_size))
    for sec_name, off, addr, size in secs:
        if sec_name == name:
            return off, addr, size
    raise SystemExit(f"section {name} not in DOL header")


def extract(dol, va, size):
    for name in (".init", ".text", ".rodata", ".data"):
        off, addr, sec_size = dol_section(dol, name)
        if addr <= va and va + size <= addr + sec_size:
            start = off + (va - addr)
            return name, dol[start:start + size]
    raise SystemExit(f"VA {va:#x}+{size:#x} is not inside a known DOL section")


def disassemble(binary, objdump):
    out = subprocess.run(
        [objdump, "-D", "-b", "binary", "-m", "powerpc", "-EB",
         "--adjust-vma=0", binary],
        capture_output=True, text=True, check=True,
    ).stdout
    insns = []
    for row in out.splitlines():
        m = re.match(r"^\s*([0-9a-f]+):\t(?:[0-9a-f]{2} )+\t?(.*)$", row)
        if not m:
            continue
        text = m.group(2).strip()
        if not text:
            continue
        parts = text.split(None, 1)
        mnemonic = parts[0]
        args = parts[1].strip() if len(parts) > 1 else ""
        insns.append([int(m.group(1), 16), mnemonic, args, text])
    return insns


def parse_int(text):
    try:
        return int(text, 0)
    except ValueError:
        return None


def branch_target(mnemonic, argstr, va):
    """Absolute target address of a PC-relative branch, or None.

    The retail region is disassembled as a raw binary at address 0, so
    objdump already prints the target in that (0-based) address space; add
    the region VA to get a real address.
    """
    if mnemonic in LOGICAL_BRANCHES:
        return None
    parts = [p.strip() for p in argstr.split(",")]
    val = parse_int(parts[-1].split("<")[0].strip())
    if val is None:
        return None
    return va + val


def mem_operand(args):
    """Split 'rD, off(rA)' -> (dest_reg, offset_text, base_reg) or None."""
    m = re.match(r"^(\w+),\s*(-?(?:0x[0-9a-fA-F]+|\d+))\((\w+)\)$", args)
    if m:
        return m.group(1), m.group(2), m.group(3)
    return None


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--name", required=True, help="function name (settings.toml)")
    ap.add_argument("--va", required=True, type=lambda s: int(s, 0))
    ap.add_argument("--size", required=True, type=lambda s: int(s, 0))
    ap.add_argument("--out", required=True, help="permuter input directory")
    ap.add_argument("--base", help="C file with only the function; copied to base.c")
    ap.add_argument("--dol", default=str(ROOT / "orig/GCNE7D/sys/main.dol"))
    ap.add_argument("--rel", action="store_true",
                    help="target is in the REL (orig/GCNE7D/sys/main.rel); "
                         "--va is a REL .text offset and symbols default to "
                         "config/GCNE7D/symbols_rel.txt. Unresolved branch "
                         "targets (imports like _savegpr_28) are emitted as "
                         "external `ext_<n>` symbols; their words are masked.")
    ap.add_argument("--symbols", default=None,
                    help="defaults to symbols.txt (DOL) or symbols_rel.txt (REL)")
    ap.add_argument("--compiler", default="2.7", help="build/compilers/GC/<ver>")
    ap.add_argument("--flags", default="",
                    help="extra flags appended after the defaults, e.g. "
                         "'-fp_contract off'")
    ap.add_argument("--keep-src", action="store_true",
                    help="keep the extracted retail region as target.bin")
    args = ap.parse_args()

    out = Path(args.out)
    out.mkdir(parents=True, exist_ok=True)

    objdump = str(ROOT / "build/tools/binutils/powerpc-eabi-objdump")
    asm = str(ROOT / "build/tools/binutils/powerpc-eabi-as")
    readelf = str(ROOT / "build/tools/binutils/powerpc-eabi-readelf")
    wibo = str(ROOT / "build/tools/wibo")
    for tool in (objdump, asm, readelf, wibo):
        if not Path(tool).is_file():
            raise SystemExit(f"missing {tool}; run scripts/fetch_tools.sh")

    if args.rel:
        if args.symbols is None:
            args.symbols = str(ROOT / "config/GCNE7D/symbols_rel.txt")
        # REL .text: file offset 0xFC, address 0x0; --va is a .text offset.
        region = Path("orig/GCNE7D/sys/main.rel").read_bytes()[
            0xFC + args.va:0xFC + args.va + args.size]
        section = ".text"
        binpath = out / "target.bin"
        binpath.write_bytes(region)
    else:
        dol = Path(args.dol).read_bytes()
        section, region = extract(dol, args.va, args.size)
        binpath = out / "target.bin"
        binpath.write_bytes(region)
    if args.symbols is None:
        args.symbols = str(ROOT / "config/GCNE7D/symbols.txt")

    syms = load_symbols(args.symbols, {section, ".rodata", ".data", ".sdata",
                                       ".sdata2", ".bss", ".sbss", ".bss2",
                                       ".init", ".text"})

    insns = disassemble(binpath, objdump)
    if not insns:
        raise SystemExit("objdump produced no instructions")

    # Pass 1: resolve lis pairs and branches.
    pending = {}          # gpr -> (lis_insn_index, high)
    patches = {}          # insn index -> replacement text
    labels = {}           # VA -> label
    hi_users = {}         # insn index -> symbol name (for @ha on the lis)

    for idx, (off, mnem, argstr, text) in enumerate(insns):
        va = args.va + off
        if mnem in BRANCH_MNEMONICS:
            target = branch_target(mnem, argstr, args.va)
            if target is not None:
                if args.va <= target < args.va + args.size:
                    labels.setdefault(target, f".L_{target:08X}")
                elif target in syms:
                    labels.setdefault(target, syms[target])
                elif args.rel:
                    # Unresolvable in-module branch (dtk-style placeholder);
                    # emit an external symbol so the assembled target.o gets
                    # the same R_PPC_REL24 the compiler candidates emit.
                    labels.setdefault(target, f"ext_{len(labels):02d}")
            continue
        if mnem == "lis" or mnem == "addis":
            parts = [p.strip() for p in argstr.split(",")]
            if len(parts) == 2:
                imm = parse_int(parts[1])
                if imm is not None:
                    pending[parts[0]] = (idx, (imm & 0xFFFF) << 16)
            continue
        mo = mem_operand(argstr) if mnem in DFORM else None
        base = mo[2] if mo else None
        off_text = mo[1] if mo else None
        if base in pending:
            lo = parse_int(off_text)
            if lo is not None:
                hi_idx, hi = pending[base]
                if lo & 0x8000:
                    lo -= 0x10000
                addr = (hi + lo) & 0xFFFFFFFF
                if addr in syms:
                    name = syms[addr]
                    hi_users[hi_idx] = name
                    patches[idx] = (mnem, f"{mo[0]}, {name}@l({base})")
                pending.pop(base, None)
    # addi rD, rA, imm after lis (address arithmetic)
    pending = {}
    for idx, (off, mnem, argstr, text) in enumerate(insns):
        if mnem in ("lis", "addis"):
            parts = [p.strip() for p in argstr.split(",")]
            if len(parts) == 2:
                imm = parse_int(parts[1])
                if imm is not None:
                    pending[parts[0]] = (idx, (imm & 0xFFFF) << 16)
            continue
        if mnem in ("addi", "addic", "addic."):
            parts = [p.strip() for p in argstr.split(",")]
            if len(parts) == 3 and parts[1] in pending and idx not in patches:
                hi_idx, hi = pending[parts[1]]
                lo = parse_int(parts[2])
                if lo is not None:
                    if lo & 0x8000:
                        lo -= 0x10000
                    addr = (hi + lo) & 0xFFFFFFFF
                    if addr in syms:
                        name = syms[addr]
                        hi_users.setdefault(hi_idx, name)
                        patches[idx] = (mnem, f"{parts[0]}, {parts[1]}, {name}@l")
                    pending.pop(parts[1], None)

    # Pass 2: emit target.s
    lines = ["\t.text", "\t.balign 4"]
    if labels.get(args.va):
        lines.append(f"\t.globl {args.name}")
    lines.append(f"{args.name}:")
    for idx, (off, mnem, argstr, text) in enumerate(insns):
        va = args.va + off
        if va in labels:
            lines.append(f"{labels[va]}:")
        if idx in hi_users:
            # turn the lis/addis into a @ha form
            parts = [p.strip() for p in argstr.split(",")]
            if mnem in ("lis", "addis"):
                if mnem == "lis":
                    lines.append(f"\tlis {parts[0]}, {hi_users[idx]}@ha")
                else:
                    lines.append(f"\taddis {parts[0]}, {parts[1]}, {hi_users[idx]}@ha")
                continue
        if idx in patches:
            new_mnem, new_args = patches[idx]
            lines.append(f"\t{new_mnem} {new_args}")
            continue
        if mnem in BRANCH_MNEMONICS:
            parts = argstr.split(",")
            target = branch_target(mnem, argstr, args.va)
            if target is not None and target in labels:
                parts[-1] = " " + labels[target]
                lines.append(f"\t{mnem} " + ",".join(parts).lstrip())
                continue
        lines.append(f"\t{text}")

    target_s = out / "target.s"
    target_s.write_text("\n".join(lines) + "\n")

    # Assemble and verify against the retail bytes (mask relocated/branch words).
    target_o = out / "target.o"
    subprocess.run([asm, "-be", "-mregnames", "-o", str(target_o), str(target_s)],
                   check=True)
    objcopy = str(ROOT / "build/tools/binutils/powerpc-eabi-objcopy")
    subprocess.run([objcopy, "-O", "binary", "--only-section=.text",
                    str(target_o), str(out / "target_check.bin")], check=True)
    built = (out / "target_check.bin").read_bytes()
    masks = {}
    rel = subprocess.run([readelf, "-r", str(target_o)],
                         capture_output=True, text=True).stdout
    for line in rel.splitlines():
        m = re.match(r"([0-9a-f]{8})\s+[0-9a-f]+\s+(R_PPC_\S+)", line)
        if not m:
            continue
        rtype = m.group(2)
        masks[int(m.group(1), 16) & ~3] = (
            0xFC000003 if rtype.endswith("REL24") else 0xFFFF0000)
    for off, mnem, _argstr, _text in insns:
        if mnem in BRANCH_MNEMONICS:
            masks[off] = masks.get(off, 0xFFFFFFFF) & 0xFC000003
    if len(built) != len(region):
        print(f"WARNING: target.o .text is {len(built):#x}, retail is "
              f"{len(region):#x}", file=sys.stderr)
    bad = []
    for i in range(0, min(len(built), len(region)), 4):
        mask = masks.get(i, 0xFFFFFFFF)
        if (int.from_bytes(built[i:i + 4], "big")
                ^ int.from_bytes(region[i:i + 4], "big")) & mask:
            bad.append(i)
    if bad:
        print(f"WARNING: {len(bad)} word(s) differ from retail at "
              f"{[hex(args.va + b) for b in bad[:8]]}", file=sys.stderr)
    (out / "target_check.bin").unlink()

    # compile.sh / settings.toml / base.c
    flags = DEFAULT_FLAGS + args.flags.split()
    if "-c" not in flags:
        flags.append("-c")
    (out / "include").mkdir(exist_ok=True)
    compile_sh = f"""#!/bin/bash
# $1 = input .c, $3 = output .o   (invoked as: compile.sh in.c -o out.o)
# Generated by tools/perm_setup.py
export MWCIncludes="{out.resolve()}/include"
exec {wibo} {ROOT / 'build/compilers/GC' / args.compiler / 'mwcceppc.exe'} \\
  {' '.join(flags)} -o "$3" "$1"
"""
    (out / "compile.sh").write_text(compile_sh)
    os.chmod(out / "compile.sh", 0o755)
    (out / "settings.toml").write_text(
        f'func_name = "{args.name}"\ncompiler_type = "mwcc"\n')
    if args.base:
        shutil.copyfile(args.base, out / "base.c")
    elif not (out / "base.c").is_file():
        (out / "base.c").write_text(
            f"/* TODO: C source for {args.name} ({section}:{args.va:#x}) */\n"
            f"void {args.name}(void) {{}}\n")
    if not args.keep_src:
        binpath.unlink()

    print(f"{args.name}: {section}:{args.va:#x} {args.size:#x} B, "
          f"{len(insns)} insns -> {out}")
    print(f"  {len(labels)} branch labels, {len(hi_users)} symbol reference(s)")
    print(f"  run: cd <permuter> && PATH={ROOT}/build/tools/binutils:$PATH "
          f"python3 permuter.py {out} -j 8")
    return 0


if __name__ == "__main__":
    sys.exit(main())
