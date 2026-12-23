#!/usr/bin/env python3
"""Generate the port's source list from what is decompiled today.

Run by CMake at configure time (port/CMakeLists.txt); also usable by hand:

    python3 port/tools/gen_port.py --out build/port-x86-32 --cxx g++ --arch-flags=-m32

What it does
  1. regenerates the twin sources (tools/find_twins.py --sources);
  2. collects candidates: the units of src/ig and src/rel that their splits
     file lists, and the twin sources;
  3. applies the textual shims in SHIMS to a copy under <out>/gen/ (src/ is
     never edited; a shimmed file is listed in the report);
  4. compiles every candidate with the host compiler (-fsyntax-only, same
     flags as the build) and keeps the ones that pass;
  5. writes <out>/sources.cmake (the list), <out>/inc/ (include overlay) and
     <out>/report.txt (compiled / shimmed / pending / replaced, with reasons).

src/runtime (CodeWarrior runtime, MSL C) and src/sdk (Dolphin SDK) are not
candidates: the host libc and the port platform layer replace them. They are
listed as "replaced" so nothing is forgotten.
"""
import argparse
import concurrent.futures
import os
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]

# Flags shared by the probe and the build (CMake reads them from sources.cmake).
CXX_FLAGS = [
    "-std=gnu++17", "-fno-exceptions", "-fno-rtti", "-fpermissive", "-w",
    # decompiled code type-puns and may test `this`; keep its wrapping rules
    "-fno-strict-aliasing", "-fwrapv", "-fno-delete-null-pointer-checks",
    "-ffp-contract=off",
]
C_FLAGS = [
    "-std=gnu11", "-w", "-fno-strict-aliasing", "-fwrapv",
    "-fno-delete-null-pointer-checks", "-ffp-contract=off",
]
# x86 only: GameCube floats are single precision, not x87 extended. An ARM
# (Vita) probe passes --no-x86-sse, since g++ rejects these there.
X86_SSE_FLAGS = ["-msse2", "-mfpmath=sse"]
DEFINES = ["PORT=1"]

# Headers of include/ exposed to port sources. The rest of include/ (stdio.h,
# string.h, stdlib.h, stdarg.h, stddef.h, stdbool.h, sdk/) is the MSL/SDK
# tree and would shadow the host libc.
OVERLAY = ["dolphin", "ig", "rel", "main", "macros.h", "global.h", "fake_tgmath.h"]

# Units never compiled by the port, with the reason.
REPLACED = [
    ("src/runtime/MSL_C", "host libc/libm replace MSL C"),
    ("src/runtime/Runtime", "CodeWarrior runtime (ptmf, destructor chain, EH): the host C++ ABI replaces it"),
    ("src/runtime/__mem.c", "CodeWarrior memory runtime: the host replaces it"),
    ("src/runtime/__va_arg.c", "CodeWarrior va_arg: the host replaces it"),
    ("src/runtime/rand.c", "MSL rand: host libc (revisit if the game needs the exact sequence)"),
    ("src/sdk", "Dolphin SDK (OS, DVD, CARD, AX, SI...): the port platform layer replaces it (P3, P5)"),
    ("src/ig/igHeap_800731B0.cpp", "the MSL heap: the host libc replaces it (port/src/msl_heap.cpp)"),
    ("src/ig/igMeta_8006F920.cpp", "the lazy heap setup: a no-op on the host heap (port/src/msl_heap.cpp)"),
    ("src/ig/ig_8001b618.cpp", "the arena allocate/free/reallocate entry: the host libc replaces it (port/src/arena_host.cpp)"),
]

# Textual shims: (name, applies-to regex on the path, search regex, replacement, reason).
# A shimmed copy goes to <out>/gen/<path>; src/ is untouched.
# Libc functions a no-arg twin thunk forwards to: the host header declares them
# with a prototype, the generated thunk without one (see the two fwd-call rows).
FWD_LIBC = ("memcpy|memmove|memset|memcmp|memchr|strcmp|strncmp|strcpy|strncpy|strlen|"
            "strchr|strrchr|strcat|strstr|sprintf|printf|atoi|atof|rand|srand|free|malloc|abort|exit")
SHIMS = [
    ("extern-c-extern", r"\.cpp$", r'extern\s+"C"\s+extern\b', 'extern "C"',
     'mwcc accepts `extern "C" extern`, g++ does not'),
    ("memset-size-t", r"ui_1b228c\.cpp$",
     r'extern "C" void\* memset\(void\* p, int c, u32 n\);',
     'extern "C" void* memset(void* p, int c, size_t n);',
     'MSL declares memset with u32; on ILP32 (x86-32, ARMv7) u32 is `unsigned long` '
     'but the host libc uses size_t = `unsigned int`, a conflicting C declaration'),
    ("libc-size-t", r"\.(cpp|c)$",
     r'(^|\n)([ \t]*(?:extern[ \t]+"C"[ \t]+)?[A-Za-z_][\w \t\*]*?\b'
     r'(?:memset|memcpy|memmove|memcmp|strncpy|strlen)\()'
     r'([^;{}\n]*?)\b(u32|unsigned long|unsigned int|unsigned|igU32|igSize)\b([^;{}\n]*)\);',
     r'\1\2\3size_t\5);',
     'the decompiled declaration uses the mwcc size type (u32/unsigned long); the '
     'host libc uses size_t, which is `unsigned int` on ILP32 (a conflicting C declaration)'),
    ("strstr-const", r"\.(cpp|c)$",
     r'char\* strstr\(char\* ([^,]+), char\* ([^)]+)\)',
     r'char* strstr(const char* \1, const char* \2)',
     'the host libc declares strstr with const arguments; the decompiled one does not'),
    ("strncpy-const", r"\.(cpp|c)$",
     r'char\* strncpy\(char\* ([^,]+), char\* ([^,]+),',
     r'char* strncpy(char* \1, const char* \2,',
     'the host libc declares strncpy with a const source; the decompiled one does not'),
    ("sdk-stdarg", r"\.(cpp|c)$",
     r'#include "sdk/msl/stdarg\.h"',
     '#include <stdarg.h>',
     'the SDK stdarg header is not in the port include overlay; the host stdarg has the same va_list'),
    ("strlen-size-t", r"\.(cpp|c)$",
     r'(^|\n)([ \t]*(?:extern[ \t]+"C"[ \t]+)?)(?:unsigned long|u32|igU32|igSize|unsigned|int)([ \t]+strlen\()',
     r'\1\2size_t\3',
     'strlen returns size_t in the host libc; the decompiled declaration uses unsigned long'),
    ("declspec-ctors", r"\.(cpp|c)$",
     r'__declspec\(section "\.ctors"\)',
     '__attribute__((section(".ctors")))',
     'mwcc `__declspec(section ...)` has no g++ spelling; the attribute selects the same section'),
    ("fwd-call-decl", r"twins/.*\.cpp$",
     rf'extern\s+"C"\s+void\s+({FWD_LIBC})\(\);\s*\n',
     '',
     'a no-arg forward-call twin thunk redeclares a libc function without its prototype, '
     'which C++ rejects (the host header already declares it)'),
    ("fwd-call-cast", r"twins/.*\.cpp$",
     rf'(?m)^([ \t]*)({FWD_LIBC})\(\);$',
     r'\1((void (*)(void))\2)();',
     'the same thunk calls it with no arguments: call through a void(*)(void) cast so the '
     'arguments stay in the registers (the passthrough the retail thunk does)'),
    ("fwd-call-cast-strchr", r"twins/.*\.cpp$",
     r'(?m)^([ \t]*)\(\(void \(\*\)\(void\)\)(strchr|strrchr)\)\(\);$',
     r'\1((void (*)(void))(char* (*)(char*, int))\2)();',
     'strchr/strrchr are an overload set in C++: cast through the exact C signature to select it'),
    ("fwd-call-cast-strstr", r"twins/.*\.cpp$",
     r'(?m)^([ \t]*)\(\(void \(\*\)\(void\)\)strstr\)\(\);$',
     r'\1((void (*)(void))(char* (*)(char*, const char*))strstr)();',
     'strstr is an overload set in C++: cast through the exact C signature to select it'),
    ("fwd-call-cast-memchr", r"twins/.*\.cpp$",
     r'(?m)^([ \t]*)\(\(void \(\*\)\(void\)\)memchr\)\(\);$',
     r'\1((void (*)(void))(void* (*)(void*, int, size_t))memchr)();',
     'memchr is an overload set in C++: cast through the exact C signature to select it'),
    ("tentative-array-extern", r"\.(cpp|c)$",
     r'(?m)^void\* (lbl_\w+)\[\];$',
     r'extern void* \1[];',
     'mwcc accepts a tentative array definition at namespace scope; C++ needs the extern'),
    ("libc-redecl", r"\.(cpp|c)$",
     r'(?m)^[ \t]*(?:extern[ \t]+"C"[ \t]+)?(?:void|char|int|s32|igS32|u32|igU32|unsigned|size_t)'
     r'(?:[ \t]+int)?[ \t]*\*?[ \t]+(?:strlen|strstr|strcmp|strncmp|strncpy|memcpy|memset|memmove|memcmp)'
     r'[ \t]*\([^;\n]*\);[ \t]*\n',
     '',
     'the host libc headers (force-included by the prelude) already declare these functions; '
     'the decompiled prototypes differ in return type or const-ness, which C++ rejects'),
]


def sh(cmd, **kw):
    return subprocess.run(cmd, capture_output=True, text=True, **kw)


# Which splits file owns each source tree. A unit missing from its splits file
# is not part of the GameCube build (a twin took its range over and the
# hand-written file was left behind), so the port must not compile it either:
# it would define the same symbols as the twin.
SPLITS = [
    ("src/ig", "config/GCNE7D/splits.txt", "ig/"),
    ("src/rel", "config/GCNE7D/splits_rel.txt", "rel/"),
]


def split_units(path):
    """Unit names of a splits file (top-level `unit:` lines)."""
    return {l[:-1] for l in (ROOT / path).read_text().splitlines()
            if l.endswith(":") and not l.startswith((" ", "\t"))}


def replaced(rel):
    """Is this unit (path relative to ROOT) provided by the port instead?"""
    for entry, _why in REPLACED:
        entry = entry.rstrip("/")
        if rel == entry or rel.startswith(entry + "/"):
            return True
    return False


def collect():
    """Candidate sources: (path relative to ROOT or absolute, kind)."""
    r = sh([sys.executable, "tools/find_twins.py", "--sources"], cwd=ROOT)
    if r.returncode:
        sys.exit("find_twins.py --sources failed:\n" + r.stdout + r.stderr)
    out = []
    for d, splits, prefix in SPLITS:
        units = split_units(splits)
        for p in sorted((ROOT / d).rglob("*")):
            if p.suffix in (".c", ".cpp") and prefix + p.relative_to(ROOT / d).as_posix() in units \
                    and not replaced(p.relative_to(ROOT).as_posix()):
                out.append(p)
    twins = ROOT / "build/GCNE7D/twins"
    out += sorted(twins.rglob("*.cpp"))
    return out


def apply_shims(path, gen):
    rel = path.relative_to(ROOT).as_posix() if path.is_relative_to(ROOT) else path.as_posix()
    text = path.read_text()
    used = []
    for name, applies, pat, repl, _why in SHIMS:
        if re.search(applies, rel) and re.search(pat, text):
            text = re.sub(pat, repl, text)
            used.append(name)
    if not used:
        return path, used
    # keep the path under gen/ unique and readable
    tag = rel.replace("/", "__")
    dest = gen / tag
    dest.parent.mkdir(parents=True, exist_ok=True)
    body = f'#line 1 "{path}"\n' + text
    if not dest.exists() or dest.read_text() != body:
        dest.write_text(body)
    return dest, used


def make_overlay(inc):
    inc.mkdir(parents=True, exist_ok=True)
    for name in OVERLAY:
        link = inc / name
        target = ROOT / "include" / name
        if link.is_symlink() or link.exists():
            link.unlink()
        link.symlink_to(target)


def probe_replaced(args):
    """Host-compile probe of a runtime/SDK unit with its own include tree."""
    cc, arch, src = args
    lang = "c++" if src.suffix in (".cpp", ".cp") else "c"
    gccinc = sh([cc, *arch, "-print-file-name=include"]).stdout.strip()
    r = sh([cc, *arch, "-x", lang, "-fsyntax-only", "-w", "-nostdinc", "-isystem", gccinc,
            "-DPORT_HOST_DEV", "-Iinclude/sdk", "-Iinclude/sdk/msl", str(src)], cwd=ROOT)
    return r.returncode == 0


def probe(args):
    cc, flags, src, inc, prelude = args
    cmd = [cc, *flags, "-fsyntax-only", "-include", str(prelude), f"-I{inc}",
           *[f"-D{d}" for d in DEFINES], *EXTRA_DEFS, str(src)]
    r = sh(cmd, cwd=ROOT)
    if r.returncode == 0:
        return None
    errs = [l for l in (r.stderr + r.stdout).splitlines() if "error" in l]
    return (errs[0] if errs else r.stderr.strip().splitlines()[-1] if r.stderr.strip() else "failed")


EXTRA_DEFS = []


def main():
    global EXTRA_DEFS
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--out", required=True, help="build directory of the port")
    ap.add_argument("--cxx", default="g++")
    ap.add_argument("--cc", default="gcc")
    ap.add_argument("--arch-flags", default="", help='e.g. "-m32" (space separated)')
    ap.add_argument("--define", action="append", default=[], help="extra -D (e.g. PORT_HOST_DEV)")
    ap.add_argument("--no-probe", action="store_true", help="list every candidate, skip the compile probe")
    ap.add_argument("--no-x86-sse", action="store_true",
                    help="drop -msse2/-mfpmath=sse (non-x86 compilers such as arm-vita-eabi-g++)")
    args = ap.parse_args()

    out = Path(args.out).resolve()
    out.mkdir(parents=True, exist_ok=True)
    arch = args.arch_flags.split()
    float_flags = [] if args.no_x86_sse else X86_SSE_FLAGS
    EXTRA_DEFS = [f"-D{d}" for d in args.define]
    prelude = ROOT / "port/include/port_prelude.h"
    inc = out / "inc"
    gen = out / "gen"
    make_overlay(inc)

    cands = collect()
    items = []  # (original, compile path, shims)
    for p in cands:
        path, used = apply_shims(p, gen)
        items.append((p, path, used))

    results = {}
    if not args.no_probe:
        jobs = []
        for orig, path, _ in items:
            if path.suffix == ".c":
                jobs.append((args.cc, [*arch, *C_FLAGS, *float_flags], path, inc, prelude))
            else:
                jobs.append((args.cxx, [*arch, *CXX_FLAGS, *float_flags, "-x", "c++"], path, inc, prelude))
        with concurrent.futures.ThreadPoolExecutor(max_workers=os.cpu_count() or 4) as ex:
            for (orig, _, _), err in zip(items, ex.map(probe, jobs)):
                results[orig] = err

    ok, pending, shimmed = [], [], []
    for orig, path, used in items:
        err = results.get(orig)
        (pending if err else ok).append((orig, path, used, err))
        if used:
            shimmed.append((orig, used))

    def disp(p):
        return p.relative_to(ROOT).as_posix() if p.is_relative_to(ROOT) else p.as_posix()

    with open(out / "sources.cmake", "w") as f:
        f.write("# Generated by port/tools/gen_port.py. Do not edit.\n")
        f.write(f'set(PORT_SOURCE_ROOT "{ROOT}")\n')
        f.write(f'set(PORT_INC_OVERLAY "{inc}")\n')
        f.write("set(PORT_CXX_FLAGS " + " ".join(f'"{x}"' for x in [*CXX_FLAGS, *float_flags]) + ")\n")
        f.write("set(PORT_C_FLAGS " + " ".join(f'"{x}"' for x in [*C_FLAGS, *float_flags]) + ")\n")
        f.write("set(PORT_DEFINES " + " ".join(f'"{x}"' for x in DEFINES) + ")\n")
        f.write("set(PORT_SOURCES\n")
        for orig, path, used, err in ok:
            f.write(f'  "{path}"\n')
        f.write(")\n")

    n_twin = sum(1 for o, *_ in ok if "build/GCNE7D/twins" in o.as_posix())
    lines = ["# port source report (generated by port/tools/gen_port.py)", ""]
    lines.append(f"compiled: {len(ok)} units ({n_twin} twin sources, {len(ok) - n_twin} hand-written)")
    lines.append(f"pending:  {len(pending)} units (do not compile with the host compiler yet)")
    lines.append(f"shimmed:  {len(shimmed)} units (copy in gen/, src/ untouched)")
    lines.append("")
    lines.append("## replaced by the port (not linked)")
    lines.append("Compile probe with the units' own include tree and the host compiler (informational):")
    for d, why in REPLACED:
        base = ROOT / d
        files = [p for p in (base.rglob("*") if base.is_dir() else [base])
                 if p.suffix in (".c", ".cpp", ".cp", ".C")]
        if args.no_probe:
            lines.append(f"- {d} ({len(files)} units): {why}")
            continue
        with concurrent.futures.ThreadPoolExecutor(max_workers=os.cpu_count() or 4) as ex:
            passed = sum(ex.map(probe_replaced, [(args.cc, arch, p) for p in files]))
        lines.append(f"- {d} ({len(files)} units, {passed} compile on the host): {why}")
    lines.append("")
    lines.append("## shims")
    for name, applies, pat, repl, why in SHIMS:
        users = [disp(o) for o, u in shimmed if name in u]
        lines.append(f"- {name}: {why}; {len(users)} units")
        lines.extend(f"    {u}" for u in users[:20])
        if len(users) > 20:
            lines.append(f"    ... and {len(users) - 20} more")
    lines.append("")
    lines.append("## pending")
    for orig, path, used, err in pending:
        lines.append(f"- {disp(orig)}: {err}")
    (out / "report.txt").write_text("\n".join(lines) + "\n")
    print("\n".join(lines[2:5]))


if __name__ == "__main__":
    main()
