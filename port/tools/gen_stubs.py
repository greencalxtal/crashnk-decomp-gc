#!/usr/bin/env python3
"""Generate loud stubs for every symbol the linked code needs and nobody defines.

    python3 port/tools/gen_stubs.py --out stubs.c --report stubs.txt \\
        --cxx g++ --arch-flags=-m32 --objects-file objects.txt

Undefined = undefined in some object, minus defined in any object, minus
exported by the host libraries (libc, libm, libstdc++, libgcc_s, found with
`<cxx> -print-file-name`). When a host library cannot be found (no 32-bit
multilib), only names that look like decomp symbols are stubbed.

Each stub is either
  - a function that calls port_trap("<symbol>") (prints the name, aborts), or
  - a data object on its own PROT_NONE pages (any access reports the symbol),
    sized from config/GCNE7D/symbols*.txt when the symbol is listed there.

Data symbols the symbols files place in .bss/.sbss are the exception: .bss is
zero at start-up, so they get a real zero-initialised definition (no game bytes
involved) instead of a guard page. The .bss symbols a 32-bit unit defines are
emitted too and win over the unit's own (this object links first, with
--allow-multiple-definition): the block keeps every neighbour at its retail
distance. Any other symbol defined twice is an error here.

Function or data is decided by, in order: the symbols files (type:function /
type:object), the name (fn_*, sub_* functions; lbl_*, __vt__* data; _ZTV/_ZTI/
_ZTS data), then the relocations that reference it (a call means function).
"""
import argparse
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
PAGE = 4096

DECOMP_LIKE = re.compile(
    r"^(fn_|lbl_|sub_|gap_|zz_|jumptable_|str_|float_|double_|__vt__|__sinit|_ZN[0-9]|_ZTV|_ZTI|_ZTS|_Z[0-9])")
# Names the host toolchain provides even when the library lookup is not possible.
HOST_LIKE = re.compile(r"^(__cxa_|__gxx_|_Unwind_|__stack_chk|__dso_handle|_GLOBAL_OFFSET_TABLE_|"
                       r"_ZNSt|_ZNKSt|_ZSt|_ZTVN10__cxxabiv|_Znw|_Zna|_Zdl|_Zda|_ZTI[A-Za-z]|"
                       r"__gmon_start__|__executable_start$|etext$|_ITM_|_init|_fini|_start|__libc|__asan|__ubsan)")


def sh(cmd):
    return subprocess.run(cmd, capture_output=True, text=True)


def nm(paths, extra=()):
    r = sh(["nm", "-P", *extra, *([paths] if isinstance(paths, str) else paths)])
    for line in r.stdout.splitlines():
        if line.endswith(":"):   # "file:" header when several files are given
            continue
        parts = line.split()
        if len(parts) >= 2:
            yield parts[0], parts[1], (int(parts[3], 16) if len(parts) > 3 else 0)


def load_symbols_files():
    """name -> (kind, size, section, address) from the dtk symbols files."""
    info = {}
    pat = re.compile(r"^(\S+)\s*=\s*([.\w]+):(0x[0-9A-Fa-f]+|[0-9A-Fa-f]+);\s*//\s*(.*)$")
    for f in sorted((ROOT / "config/GCNE7D").glob("symbols*.txt")):
        for line in f.read_text().splitlines():
            m = pat.match(line)
            if not m:
                continue
            name, section, addr, attrs = m.groups()
            kind = re.search(r"type:(\w+)", attrs)
            size = re.search(r"size:(0x[0-9A-Fa-f]+|\d+)", attrs)
            info[name] = (kind.group(1) if kind else None,
                          int(size.group(1), 0) if size else 0,
                          section, int(addr, 16))
    return info


def bss_regions(bss, info):
    """One block per retail .bss section with the symbols as labels in it: mwcc
    code addresses a unit's data as base symbol + offset, so neighbours must
    keep their retail distance. REL addresses are section-relative (small)."""
    spans = {}
    for _, size, section, addr in [*info.values(), *bss]:
        key = (section, addr >= 0x80000000)
        lo, hi = spans.get(key, (addr, addr))
        spans[key] = (min(lo, addr), max(hi, addr + max(size, 4)))
    lines, blocks = [], {}
    for name, _, section, addr in bss:
        key = (section, addr >= 0x80000000)
        lo, hi = spans[key]
        lo &= ~31
        if key not in blocks:
            blocks[key] = f"port_bss_{len(blocks)}"
            lines.append(f'char {blocks[key]}[{hi - lo}] '
                         f'__attribute__((aligned(32), used, section(".bss.portbss")));')
        lines.append(f'__asm__(".globl \\"{c_escape(name)}\\"\\n'
                     f'.set \\"{c_escape(name)}\\", {blocks[key]} + 0x{addr - lo:X}");')
    return lines


def self_check():
    info = {"a": ("object", 8, ".bss", 0x80000010), "b": ("object", 4, ".bss", 0x80000018),
            "r": ("object", 4, ".bss", 0x10)}
    out = bss_regions([("b", 4, ".bss", 0x80000018), ("r", 4, ".bss", 0x10)], info)
    assert "port_bss_0[28]" in out[0] and "port_bss_0 + 0x18" in out[1] and "port_bss_1 + 0x10" in out[3], out


def host_exports(cxx, arch):
    """Set of symbols the host libraries export, or None if a library is missing."""
    names, missing = set(), []
    for lib in ("libc.so.6", "libm.so.6", "libstdc++.so.6", "libgcc_s.so.1"):
        p = sh([cxx, *arch, f"-print-file-name={lib}"]).stdout.strip()
        if not p or not Path(p).is_file():
            missing.append(lib)
            continue
        for n, t, _ in nm(p, ("-D", "--defined-only")):
            names.add(n.split("@")[0])
    return names, missing


def target_exports(cxx, arch):
    """Defined symbols of the target's static libraries (cross builds).

    The host lookup above cannot see a cross toolchain's libc: ask the compiler
    where its libc/libm/libstdc++/libgcc are, then read them (and the psp2
    `lib*_stub.a` next to them) with the target nm. Empty when even libc is not
    found, so the caller can fall back to the decomp-like name filter."""
    libs = []
    for lib in ("libc.a", "libm.a", "libstdc++.a", "libgcc.a", "libgcc_eh.a"):
        p = sh([cxx, *arch, f"-print-file-name={lib}"]).stdout.strip()
        if p and Path(p).is_file():
            libs.append(Path(p))
    if not libs:
        return set()
    libdir = libs[0].parent
    libs += sorted(libdir.glob("lib*_stub.a"))
    nmtool = sh([cxx, *arch, "-print-prog-name=nm"]).stdout.strip() or "nm"
    names = set()
    for lib in libs:
        for line in sh([nmtool, "--defined-only", str(lib)]).stdout.splitlines():
            parts = line.split()
            if len(parts) >= 3:
                names.add(parts[2].split("@")[0])
    return names


def batches(objects, size=500):
    """Argument lists for one nm/objdump run each: a run per object takes minutes."""
    objects = [str(o) for o in objects]
    return [objects[i:i + size] for i in range(0, len(objects), size)]


def call_targets(objects, arch_is_32):
    """Symbols that some object calls (PLT32/PC32 relocation in a code section)."""
    calls, data_refs = set(), set()
    for batch in batches(objects):
        r = sh(["objdump", "-r", *batch])
        sect = ""
        for line in r.stdout.splitlines():
            m = re.match(r"RELOCATION RECORDS FOR \[(.*)\]", line)
            if m:
                sect = m.group(1)
                continue
            m = re.match(r"[0-9a-f]+\s+(R_\w+)\s+(\S+)", line)
            if not m or not sect.startswith(".text"):
                continue
            typ, sym = m.groups()
            sym = re.sub(r"[-+]0x[0-9a-f]+$", "", sym)
            if typ in ("R_X86_64_PLT32", "R_386_PLT32", "R_ARM_CALL", "R_ARM_JUMP24",
                       "R_ARM_PC24", "R_ARM_THM_CALL", "R_ARM_THM_JUMP24", "R_ARM_PLT32"):
                calls.add(sym)
            elif typ in ("R_386_PC32",) and arch_is_32:
                calls.add(sym)
            else:
                data_refs.add(sym)
    return calls, data_refs


def c_escape(s):
    return s.replace("\\", "\\\\").replace('"', '\\"')


def main():
    self_check()
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--out", required=True)
    ap.add_argument("--report", required=True)
    ap.add_argument("--cxx", default="g++")
    ap.add_argument("--arch-flags", default="")
    ap.add_argument("--objects-file", required=True, help="text file, one object path per line")
    ap.add_argument("--provided", default="", help="file of symbol names already defined by generated data (gen_data.py)")
    args = ap.parse_args()
    arch = args.arch_flags.split()
    names = [l.strip() for l in Path(args.objects_file).read_text().splitlines() if l.strip()]
    objs = [Path(o) for o in names if Path(o).is_file()]
    if not objs:
        sys.exit("gen_stubs: no object files found in " + args.objects_file)

    defined, undefined, unit_bss, twice = set(), set(), {}, set()
    for batch in batches(objs):
        for n, t, size in nm(batch):
            if t == "U":
                undefined.add(n)
            elif t not in ("w", "v"):
                # __x86.get_pc_thunk.*: GCC repeats them per object, the linker merges them
                if t in "TDRB" and n in defined and not n.startswith("__x86."):
                    twice.add(n)
                defined.add(n)
                if t == "B":
                    unit_bss[n] = size
    if twice:   # the link itself allows them, see above
        sys.exit("gen_stubs: defined in more than one object: " + ", ".join(sorted(twice)))
    # port_* is the port's own API (port_stub.h); the tables it declares come
    # from the generated file itself.
    need = {n for n in undefined - defined if not n.startswith(("port_", "_ZN3vgx"))}
    if args.provided and Path(args.provided).is_file():
        provided = {l.strip() for l in Path(args.provided).read_text().splitlines() if l.strip()}
        need -= provided
    host, missing = host_exports(args.cxx, arch)
    note = ""
    if missing:
        target = target_exports(args.cxx, arch)
        if target:
            note = f"host libraries not found ({', '.join(missing)}): using the target libraries' symbols"
            need = {n for n in need if n not in target and not HOST_LIKE.match(n)}
        else:
            note = f"host libraries not found ({', '.join(missing)}): stubbing decomp-like names only"
            need = {n for n in need if DECOMP_LIKE.match(n) and not HOST_LIKE.match(n)}
    else:
        need = {n for n in need if n not in host and not HOST_LIKE.match(n)}

    info = load_symbols_files()
    calls, _ = call_targets(objs, "-m32" in arch)

    fns, datas, bss = [], [], []
    for n in sorted(need):
        kind, size, section, addr = info.get(n, (None, 0, "", 0))
        if kind == "function":
            fns.append(n)
        elif kind == "object":
            if section in (".bss", ".sbss", ".sbss2"):
                bss.append((n, size, section, addr))
            else:
                datas.append((n, size))
        elif re.match(r"^(fn_|sub_)", n):
            fns.append(n)
        elif re.match(r"^(lbl_|__vt__|_ZTV|_ZTI|_ZTS|float_|double_|str_|jumptable_|gap_)", n):
            datas.append((n, 0))
        elif n in calls:
            fns.append(n)
        else:
            datas.append((n, 0))
    # 64-bit objects outgrow their retail slot: leave those where they are.
    if objs[0].read_bytes()[4] == 1:
        for n, unit_size in sorted(unit_bss.items()):
            _, size, section, addr = info.get(n, (None, 0, "", 0))
            if section in (".bss", ".sbss", ".sbss2"):
                bss.append((n, max(size, unit_size), section, addr))

    out = ["/* Generated by port/tools/gen_stubs.py. Do not edit. */",
           '#include "port_stub.h"', ""]
    out.append(f"/* {len(fns)} function stubs, {len(datas)} data stubs, {len(bss)} zero-filled .bss */")
    out.append("")
    for i, n in enumerate(fns):
        # returns 0 so that survey mode (PORT_TRAP=continue) sees a null result
        out.append(f'long long port_fn_{i}(void) __asm__("{c_escape(n)}");')
        out.append(f'long long port_fn_{i}(void) {{ port_trap("{c_escape(n)}", __builtin_return_address(0)); return 0; }}')
    out.append("")
    out.append("const char *const port_fn_stub_names[] = {")
    out += [f'    "{c_escape(n)}",' for n in fns] or ["    0,"]
    out.append("};")
    out.append(f"const size_t port_fn_stub_count = {len(fns)};")
    out.append("")
    spans = []
    for i, (n, size) in enumerate(datas):
        span = max(PAGE, (max(size, 4) + PAGE - 1) // PAGE * PAGE)
        spans.append(span)
        out.append(f'char port_data_{i}[{span}] __asm__("{c_escape(n)}") '
                   f'__attribute__((aligned({PAGE}), used, section(".bss.portdata")));')
    out.append("")
    out.append("const port_data_stub port_data_stubs[] = {")
    for i, (n, size) in enumerate(datas):
        out.append(f'    {{"{c_escape(n)}", port_data_{i}, {size or 4}, {spans[i]}}},')
    if not datas:
        out.append('    {0, 0, 0, 0},')
    out.append("};")
    out.append(f"const size_t port_data_stub_count = {len(datas)};")
    out.append("")
    out.append("/* .bss/.sbss: zero at start-up, so a plain definition is the real value. */")
    out += bss_regions(bss, info)
    Path(args.out).write_text("\n".join(out) + "\n")

    rep = [f"# stubs: {len(fns)} functions (trap), {len(datas)} data (PROT_NONE), {len(bss)} .bss (zero-filled)"]
    if note:
        rep.append(f"# {note}")
    rep.append("")
    rep.append("## functions")
    rep += [f"{n}" for n in fns]
    rep.append("")
    rep.append("## data")
    rep += [f"{n}\t{size or 4}" for n, size in datas]
    rep.append("")
    rep.append("## bss")
    rep += [f"{n}\t{max(size, 4)}" for n, size, *_ in bss]
    Path(args.report).write_text("\n".join(rep) + "\n")
    print(f"stubs: {len(fns)} functions, {len(datas)} data, {len(bss)} .bss" + (f" ({note})" if note else ""))


if __name__ == "__main__":
    main()
