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
OVERLAY = ["dolphin", "ig", "rel", "main", "macros.h", "global.h", "fake_tgmath.h",
           "postrace_inl.h", "vvfs.h"]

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
     r'__declspec\(section "(\.ctors|\.rodata)"\)',
     r'__attribute__((section("\1")))',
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
     r'(?m)^(void\*|char) (lbl_\w+)\[\];$',
     r'extern \1 \2[];',
     'mwcc accepts a tentative array definition at namespace scope; C++ needs the extern'),
    ("libc-redecl", r"\.(cpp|c)$",
     r'(?m)^[ \t]*(?:extern[ \t]+(?:"C"[ \t]+)?)?(?:void|char|int|s32|igS32|u32|igU32|unsigned|size_t)'
     r'(?:[ \t]+(?:int|long))?[ \t]*\*?[ \t]+(?:strlen|strstr|strcmp|strncmp|strcpy|strncpy|strcat|strncat|'
     r'strchr|strrchr|memcpy|memset|memmove|memcmp|rand|strtoul)'
     r'[ \t]*\([^;\n]*\);[ \t]*\n',
     '',
     'the host libc headers (force-included by the prelude) already declare these functions; '
     'the decompiled prototypes differ in return type or const-ness, which C++ rejects'),
    ("tgmath-path", r"\.cpp$", r'#include "include/fake_tgmath\.h"', '#include "fake_tgmath.h"',
     'the port has no repository root on its include path, only the overlay of include/'),
    ("va-copy", r"rel_138f60\.cpp$", r'args\[0\] = ap\[0\];', 'va_copy(args, ap);',
     'the copy relies on va_list being an array type, which it is not on every host'),
    ("size-t-typedef", r"\.(cpp|c)$",
     r'(?m)^[ \t]*typedef unsigned long size_t;',
     '',
     'the host headers define size_t, as `unsigned int` on ILP32'),
    ("fwd-call-args", r"twins/.*\.cpp$",
     rf'return ({FWD_LIBC})\((a0[^)]*)\);',
     lambda m: "return ((int (*)(%s))%s)(%s);" % (
         ", ".join("double" if a.strip()[0] == "f" else "void*" for a in m[2].split(",")), m[1], m[2]),
     'a thunk that passes every argument register on: call the libc function through that type'),
    ("fwd-call-args-decl", r"twins/.*\.cpp$",
     rf'(?m)^extern "C" int (?:{FWD_LIBC})\([^)]*\);$',
     '',
     'the matching declaration, which contradicts the host header'),
    ("bus-clock", r"\.(cpp|c)$",
     r'\*\((?:volatile )?(?:u32|igU32)\*\)0x800000F8',
     '162000000u',
     'the OS globals in low memory are not mapped on the host; 162 MHz is the retail bus clock'),
    ("refcount-byte", r"ig/ig(A_4f5f8|A_589a4|A_5a8b4|Meta_80058A78|Meta_80058B68)\.cpp$",
     r'(\((?:igU8|Byte5)\*\)\(\(char\*\)|\(\(igU8\*\))((?:self|pool) \+ )([45])\)',
     lambda m: f"{m[1]}{m[2]}{11 - int(m[3])})",
     'the reference word at +4 holds the pool id in its top byte and the count in the low 23 bits; '
     'the code reaches the top bytes by address, which is mirrored in the word on a little-endian host'),
    ("refcount-byte-arena", r"ig/igArena_1abd0\.cpp$",
     r'\*\(igU8\*\)&pool->_refCount',
     '((igU8*)&pool->_refCount)[3]',
     'same top byte of the reference word, reached through the member'),
]


BITFIELD_WHY = ("mwcc allocates bitfields from the most significant bit, the little-endian hosts from "
                "the least: reverse the fields of each word so masks on the whole word still agree")
BITFIELD = r"[ \t]*(?:(?:volatile|const|unsigned|signed)[ \t]+)*\w+[ \t]*\w*[ \t]*:[ \t]*\d+[ \t]*;"
FIELD_PARTS = re.compile(r"[ \t]*(.*?)[ \t]*(\w*)[ \t]*:[ \t]*(\d+)[ \t]*;")
COMMENT = r"(?://[^\n]*|/\*(?:[^*]|\*(?!/))*\*/)"
BITFIELD_RUN = re.compile(rf"(?m)(?:^|(?<=\{{)){BITFIELD}(?:(?:\s|{COMMENT})*{BITFIELD})*")


def type_bits(typ):
    if re.search(r"(8|char)$", typ):
        return 8
    return 16 if re.search(r"(16|short)$", typ) else 32


def reverse_bitfields(text):
    """Emit every run of bitfields in the bit order mwcc gives it."""
    def run(m):
        fields = []
        for f in re.finditer(BITFIELD, re.sub(COMMENT, "", m[0])):
            typ, name, width = FIELD_PARTS.match(f[0]).groups()
            if typ in ("", "unsigned", "signed") and name in ("int", "char", "short"):
                typ, name = f"{typ} {name}".strip(), ""
            elif not typ:
                typ, name = name, ""
            if typ in ("case", "goto", "return", "public", "private", "protected"):
                return m[0]
            fields.append((typ, name, int(width)))
        unit = max(type_bits(t) for t, _, _ in fields)
        wide = next(t for t, _, _ in fields if type_bits(t) == unit)
        out, word, used = [], [], 0
        for f in fields + [None]:
            if f:
                word.insert(0, f)
                used += f[2]
            elif used:      # unused low bits of the last word
                word.insert(0, (wide, "", unit - used))
                used = unit
            if used > unit:
                raise ValueError(f"bitfield {f[1]} crosses a word: {m[0]}")
            if used == unit:
                out += [f"{t} {n} : {w};" for t, n, w in word]
                word, used = [], 0
        # one line per retail line, so that diagnostics keep their numbers
        return " ".join(out) + "\n" * m[0].count("\n")
    return BITFIELD_RUN.sub(run, text)


STATIC_WHY = ("other units and the retail data use the mwcc symbol name of the static member; "
              "without it the host links two separate variables")
VTABLE_WHY = ("mwcc's vptr points at the two header words of the vtable, the host's past them: a class that "
              "introduces virtuals gets two dummy ones, so slot n is read at 8 + 4n of the retail table")
VTABLE_DUMMIES = [f"virtual void _mwccHeader{n}() {{}}" for n in range(2)]
CLASS_HEAD = re.compile(r"\b(?:class|struct)\s+\w+\s*\{")
NOT_CODE = re.compile(rf"{COMMENT}|\"(?:[^\"\\\n]|\\.)*\"|'(?:[^'\\\n]|\\.)*'")


def vtable_headers(text):
    """Add the dummy virtuals to each class without a base that lacks them.

    shortcut: the host puts the vptr at 0 even when members precede the first
    virtual (about 70 classes, nearly all in the REL), and a virtual destructor
    called by `delete` gets no mwcc flag argument; fix when such a unit runs.
    """
    if "virtual" not in text:
        return text
    code = NOT_CODE.sub(lambda m: re.sub(r"[^\n]", " ", m[0]), text)   # same offsets
    macros = re.findall(r"#[ \t]*define[ \t]+(\w+)[^\n]*\bvirtual\b", code)
    virtual = re.compile(r"\b(?:" + "|".join(["virtual", *macros]) + r")\b")
    adds = []
    for m in CLASS_HEAD.finditer(code):
        end, depth, own = m.end(), 1, []   # own: the body without nested braces
        while depth and end < len(code):
            depth += {"{": 1, "}": -1}.get(code[end], 0)
            if depth == 1:
                own.append(code[end])
            end += 1
        own = "".join(own)
        first = virtual.search(own)
        if first and not re.search(r"VT_HEADER|_portHeader|_mwcc_header|_twinHeader", own):
            # the host gives a virtual destructor two slots; `delete` uses the second
            dtor = re.match(r"virtual\s+~", own[first.start():])
            adds.append((m.end(), " " + "; ".join(VTABLE_DUMMIES[:1 if dtor else 2]) + ";"))
    for at, add in reversed(adds):
        text = text[:at] + add + text[at:]
    return text


def static_names(text):
    """Give a class's static `_Meta` its mwcc symbol name (`_Meta__13igNamedObject`)."""
    def run(m):
        cls = re.findall(r"\bclass (\w+)[^;{]*\{", text[:m.start()])[-1]
        return f'{m[1]} __asm__("_Meta__{len(cls)}{cls}");'
    return re.sub(r"(static igMetaObject\* _Meta);", run, text)


def fix_layout(text):
    return static_names(vtable_headers(reverse_bitfields(text)))


def self_check():
    got = reverse_bitfields("    u32 a : 24; /* x */\n    flagT b : 1;\n    u32 w; /* y */\n    u8 c : 1;\n    u8 d : 7;\n")
    want = "u32  : 7; flagT b : 1; u32 a : 24;\n\n    u32 w; /* y */\nu8 d : 7; u8 c : 1;\n\n"
    assert got == want, got
    code = "    case 3:\n    default: x = a ? b : 1;\n"
    assert reverse_bitfields(code) == code
    assert reverse_bitfields("struct { u32 a : 8; u32 b : 24; } s;") == "struct {u32 b : 24; u32 a : 8; } s;"
    two, one = (" " + "; ".join(VTABLE_DUMMIES[:n]) + ";" for n in (2, 1))
    code = ("#define V(n) virtual void v##n();\nstruct A {%s V(0) };\nclass B {%s virtual ~B(); };\n"
            "struct C : A { virtual void c(); };\nstruct D { struct E {%s virtual void e(); }; int d; };\n"
            "struct F { TWIN_MWCC_VT_HEADER(); virtual void f(); }; // struct G { virtual\n")
    assert vtable_headers(code % ("", "", "")) == code % (two, one, two), vtable_headers(code % ("", "", ""))
    got = static_names("class A;\nclass igB : public A {\n    static igMetaObject* _Meta;\n};\n")
    assert '_Meta __asm__("_Meta__3igB");' in got, got

    def shim(name, code):
        _, _, pat, repl, _ = next(s for s in SHIMS if s[0] == name)
        return re.sub(pat, repl, code)
    assert shim("libc-redecl", 'extern "C" char* strcpy(char* d, const char* s);\nextern "C" int strcpyx(int);\n') \
        == 'extern "C" int strcpyx(int);\n'
    assert shim("bus-clock", "x = *(volatile u32*)0x800000F8 / 4;") == "x = 162000000u / 4;"
    _, _, pat, repl, _ = next(s for s in SHIMS if s[0] == "refcount-byte")
    got = re.sub(pat, repl, "*(igU32*)((char*)self + 4) = *(igU8*)((char*)self + 5) + *((igU8*)self + 4);")
    assert got == "*(igU32*)((char*)self + 4) = *(igU8*)((char*)self + 6) + *((igU8*)self + 7);", got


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
            name = p.relative_to(ROOT / d).as_posix()
            # the factory's units are named `auto/tu_x.cpp`, without the `rel/` prefix
            if p.suffix in (".c", ".cpp") and (prefix + name in units or name in units) \
                    and not replaced(p.relative_to(ROOT).as_posix()):
                out.append(p)
    # array constructor/destructor helpers: plain C++, no host equivalent
    out.append(ROOT / "src/runtime/runtime_80006ef0.cpp")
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
    for name, fix in (("bitfield-order", reverse_bitfields), ("vtable-header", vtable_headers),
                      ("static-name", static_names)):
        fixed = fix(text)
        if fixed != text:
            text = fixed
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
    """Links to the headers of OVERLAY; a header that needs fix_layout is a fixed copy."""
    keep = set()
    for name in OVERLAY:
        if (inc / name).is_symlink():   # whole-directory links of older builds
            (inc / name).unlink()
        target = ROOT / "include" / name
        for src in sorted(target.rglob("*")) if target.is_dir() else [target]:
            if not src.is_file():
                continue
            dest = inc / src.relative_to(ROOT / "include")
            dest.parent.mkdir(parents=True, exist_ok=True)
            keep.add(dest)
            text = src.read_text(errors="surrogateescape")
            fixed = fix_layout(text)
            for shim, _, pat, repl, _ in SHIMS:
                if shim in ("size-t-typedef", "libc-redecl"):
                    fixed = re.sub(pat, repl, fixed)
            body = f'#line 1 "{src}"\n' + fixed
            if fixed == text:
                if not (dest.is_symlink() and dest.readlink() == src):
                    dest.unlink(missing_ok=True)
                    dest.symlink_to(src)
            elif dest.is_symlink() or not dest.exists() \
                    or dest.read_text(errors="surrogateescape") != body:
                dest.unlink(missing_ok=True)
                dest.write_text(body, errors="surrogateescape")
    for old in inc.rglob("*"):
        if not old.is_dir() and old not in keep:
            old.unlink()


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
    self_check()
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
    for name, why in [(s[0], s[4]) for s in SHIMS] + [("bitfield-order", BITFIELD_WHY), ("vtable-header", VTABLE_WHY),
                                                       ("static-name", STATIC_WHY)]:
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
