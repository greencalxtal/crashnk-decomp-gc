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
OVERLAY = ["dolphin", "ig", "rel", "main", "png", "macros.h", "global.h", "fake_tgmath.h",
           "postrace_inl.h", "target_cam.h", "vvfs.h"]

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
    ("gfc-endian", r"rel_13fb60\.cpp$",
     r'd->read\(h, (&magic|&vv\.\w+|vv\.(?:sizes|cksum|names)), ([^;]*?)\)\) return 3;',
     r'port_be32_read(d->read(h, \1, \2), \1, \2)) return 3;',
     'assets.gfc is big-endian; its path table (vv.strs) stays as read: only its text is used'),
    ("net-endian", r"rel/rel_(16f22c|16fea0|170b24|1716ec|1719b0|171f98|17384c)\.cpp$",
     r'\((\w+) >> 24\) \+ \(\(\(\1 >> 8\) & 0xFF00\) \+ \(\(\1 << 8\) & 0xFF0000\) \+ \(\1 << 24\)\)',
     r'(\1)',
     'the network bit stream is little-endian and retail swaps each word; on the host it is right already'),
    ("net-endian-constant", r"rel/rel_16b2a4\.cpp$", r'\b0x01000000\b', '1',
     'packet type 1 written as the byte-swapped constant; the host writes the low byte first'),
    ("gxcolor-by-address", r"ig_800c008c\.cpp$", r'(?<=struct GXColor \{\n    igU8 r, g, b, a;)', ' ~GXColor() {}',
     'the PowerPC ABI passes a struct by address (see GXStruct.h in GX_SHIMS)'),
    ("palette-endian", r"ig/ig_800e790c\.cpp$", r'DCStoreRange(NoSync)?\((pal|dst), (0x400|count \* 2)\);',
     lambda m: f"port_be16_swap({m[2]}, {'256' if m[2] == 'pal' else 'count'}); {m[0]}",
     'the renderer reads palettes as the GameCube stores them, big-endian; the code writes host halfwords'),
    ("ui-stream-endian", r"rel_1(a03f0|a0b04|a13f0|a4574|b03f4|b06cc|b0ebc|b8f28|b9d8c|ba1bc|ba674|c76d4)\.cpp$",
     r'\bmemcpy\((?!key,|name,|item\.buf,|sub, reader->cursor, 0x44\)|buf, arg0->cursor, 0x10\)|arg0 \+ 0x1C,|lbl_1_bss_4DFF0\[0\],)([^;]*?), '
     r'(\w+->cur(?:sor)?|cursor\(\w+\)|cur), (\w+)\);',
     r'port_be32_copy(\1, \2, \3);',
     'the menu scripts are big-endian words; only the names (0x10/0x20 bytes) and the string pool are text'),
    ("ui-element-endian", r"rel_1a4574\.cpp$", r'\bmemcpy\(sub, reader->cursor, 0x44\);',
     r'memcpy(sub, reader->cursor, 0x44); port_be32_read(1, sub + 0x20, 0x24);',
     'a menu element: a name of 0x20 bytes, then big-endian words'),
    ("dct-endian", r"rel_179f34\.cpp$", r'(?<=TableInner\* inner, s32 total\) \{\n)',
     '    if (*(u32*)inner == 0x2222) {\n'
     '        port_be32_read(1, inner, 0xC);\n'
     '        port_be32_read(1, (char*)inner + 0xC, inner->count * 0xC);\n'
     '    }\n',
     'a .dct dictionary: big-endian header (0x22220000, buckets, entries) and 12-byte entries, then text'),
    ("vv-handler-type", r"rel_1(3fb60|40c00)\.cpp$",
     r'\b(u8|Byte) type;(\s+)\1 pad\[11\];',
     r'\1 pad0[3];\2\1 type;\2\1 pad[8];',
     'the table in lbl_1_rodata_16340 is copied as words: its type byte ends up last in its word'),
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
    ("libpng-stdio", r"png/png_80152e24\.cpp$",
     r'struct FILE \{[^}]*\};|(?m:^extern FILE __files\[\];$|^#define stderr .*$)',
     lambda m: '#include <stdio.h>' if m[0].startswith('struct') else '',
     'the host stdio.h has FILE and stderr'),
    ("libpng-files-decl", r"png/png_8015c510\.cpp$", r'(?m)^char __files\[\];.*$', '',
     'stderr comes from the host stdio.h (stderr-decl, stderr-stream)'),
    ("mwcc-memcpy", r"png/png_80154b64\.cpp$", r'\b__memcpy\(', 'memcpy(',
     '__memcpy is the mwcc intrinsic'),
    ("declspec-sdata2", r"zlib/zlib_80165444\.cpp$", r'__declspec\(section "\.sdata2"\) ', '',
     'the small-data section only matters to mwcc'),
    ("declspec-ctors", r"\.(cpp|c)$",
     r'__declspec\(section "(\.ctors|\.rodata)"\)',
     r'__attribute__((section("\1")))',
     'mwcc `__declspec(section ...)` has no g++ spelling; the attribute selects the same section'),
    ("fwd-pow-name", r"twins/.*\.cpp$", r'\bint pow\(WORDS\(PARAM\)', 'int game_pow(WORDS(PARAM)',
     'a game thunk named pow would replace the host libm pow, which its target __ieee754_pow calls: recursion'),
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
     r'(?m)^(void\*|char|u8|u32) (lbl_\w+)\[\];$',
     r'extern \1 \2[];',
     'mwcc accepts a tentative array definition at namespace scope; C++ needs the extern'),
    ("strstr-void", r"tu_04(98c4|a48c)\.cpp$",
     r'extern "C" void\* strstr\(const void\* a, const void\* b\);',
     'static inline void* strstr(const void* a, const void* b) { return (void*)strstr((const char*)a, (const char*)b); }',
     'these units call strstr on byte and void pointers: an overload forwards to the host one'),
    ("stderr-decl", r"\.cpp$",
     r'(?m)^int fprintf\(void ?\* ?(?:stream|fp), const char ?\* ?fmt, \.\.\.\);$', '#include <stdio.h>',
     'the host stdio.h declares fprintf with FILE*'),
    ("stderr-stream", r"\.cpp$",
     r'fprintf\((?:&__files\[0x[aA]0\]|\(void\*\)\(\(char\*\)__files \+ 0xA0\)|__files \+ 0xA0), ', 'fprintf(stderr, ',
     'the third 0x50-byte MSL FILE is stderr'),
    ("fabsf-decl", r"rel_e7ea4\.cpp$", r'(?m)^extern "C" float fabsf\(float\);$', '',
     'the host math headers already declare fabsf'),
    ("libc-redecl", r"\.(cpp|c)$",
     r'(?m)^[ \t]*(?:extern[ \t]+(?:"C"[ \t]+)?)?(?:void|char|int|s32|igS32|u32|igU32|unsigned|size_t)'
     r'(?:[ \t]+(?:int|long))?[ \t]*\*?[ \t]+(?:strlen|strstr|strcmp|strncmp|strcpy|strncpy|strcat|strncat|'
     r'strchr|strrchr|memcpy|memset|memmove|memcmp|rand|strtoul)'
     r'[ \t]*\([^;\n]*\);[ \t]*\n',
     '',
     'the host libc headers (force-included by the prelude) already declare these functions; '
     'the decompiled prototypes differ in return type or const-ness, which C++ rejects'),
    ("gx-fifo", r"igA_800B4F90\.cpp$", r"\*\(volatile ([fu])(8|16|32)\*\)0xCC008000 = ([^;]+);",
     r"port_fifo_\1\2(\3);",
     "the renderer's vertex writers store to the GX FIFO by address"),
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
     lambda m: "return ((int (*)(%s))%s%s)(%s);" % (
         ", ".join("double" if a.strip()[0] == "f" else "void*" for a in m[2].split(",")),
         # an overload set in C++: the exact C signature selects one
         "(char* (*)(char*, int))" if m[1] in ("strchr", "strrchr") else "", m[1], m[2]),
     'a thunk that passes every argument register on: call the libc function through that type'),
    ("fwd-call-args-decl", r"twins/.*\.cpp$",
     rf'(?m)^extern "C" int (?:{FWD_LIBC})\([^)]*\);$',
     '',
     'the matching declaration, which contradicts the host header'),
    ("libm-pow", r"twins/.*\.cpp$",
     r'(?m)^extern "C" int pow\([^)]*\) \{\n[^}]*\}$',
     '',
     "the game's pow would replace the host libm's, which __ieee754_pow calls: endless recursion"),
    ("libm-double", r"\.(cpp|c)$",
     r'\b(?:f32|f64|float|double)(\s+(?:sin|cos|tan|asin|acos|atan)\s*\()\s*(?:f32|float)(?:\s+\w+)?\s*\)\s*;',
     r'double\1double);',
     'libm takes and returns double; the PowerPC ABI hides a float prototype, ARM passes garbage'),
    ("bus-clock", r"\.(cpp|c)$",
     r'\*\((?:volatile )?(?:u32|igU32)\*\)0x800000F8',
     '162000000u',
     'the OS globals in low memory are not mapped on the host; 162 MHz is the retail bus clock'),
    ("u64-halves", r"rel/rel_138d64\.cpp$",
     r'(\(unsigned int\)\(value >> 32\))(,\s*)(\(unsigned int\)value)\b',
     r'\3\2\1',
     'a 64-bit argument passed as (high, low) registers; a little-endian host takes (low, high)'),
    ("alarm-thread", r"ig/ig_8003df74\.cpp$",
     r'_alarm\.start = \(igU32\)thread;',
     '_alarm.start = (igS64)((igU64)(igU32)thread << 32);',
     'fn_8003DF50 reads the thread at +0x24, the low word of start on the console and the high one here'),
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

    shortcut: a virtual destructor called by `delete` gets no mwcc flag
    argument; fix when such a unit runs (late_vptr already passes it).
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


LATE_WHY = ("mwcc puts the vptr where the first virtual is declared, the host always at 0: a class with members "
            "before its first virtual gets an explicit pointer there, and its virtuals become calls through it")
LATE_HEAD = re.compile(r"\b(?:class|struct)\s+(\w+)\s*(?::([^{};()]*))?\{")
LATE_VIRTUAL = re.compile(r"\bvirtual\s+(?:([\w:<>\s*&]+?)\s*\b(\w+)|~\w+)\s*\(((?:[^();]|\([^()]*\))*)\)\s*(const)?\s*(?:=\s*0\s*)?;")
LATE_MACRO = re.compile(r"^[ \t]*#[ \t]*define[ \t]+(\w+)\((\w+)\)((?:[^\n]*\\\n)*[^\n]*)", re.M)
LATE_HEADERS = {}


def blank(text):
    """The text without comments, literals and preprocessor lines, at the same offsets."""
    code = NOT_CODE.sub(lambda m: re.sub(r"[^\n]", " ", m[0]), text)
    return re.sub(r"^[ \t]*#(?:[^\n]*\\\n)*[^\n]*", lambda m: re.sub(r"[^\n]", " ", m[0]), code, flags=re.M)


def late_params(params):
    """(declarations, types, names) of a parameter list; unnamed ones get a name."""
    decls, types, names = [], [], []
    for i, p in enumerate(re.split(r",(?![^()]*\))", params)):
        p = p.split("=")[0].strip()
        if p in ("", "void"):
            continue
        ptr = re.match(r"(.*\(\s*\*)\s*(\w*)\s*(\).*)$", p, re.S)    # function pointer
        m = ptr or re.match(r"(.*?[\s*&])(\w+)\s*((?:\[\w*\])?)$", p, re.S)
        if not ptr and (not m or m[2] in ("int", "char", "short", "long", "float", "double", "unsigned", "signed", "const")
                        or not re.sub(r"\b(const|struct|class|unsigned|signed)\b", "", m[1]).strip()):
            m = re.match(r"(.*)()()$", p, re.S)
        typ, name, tail = m[1].strip(), m[2] or f"_a{i}", m[3]
        if tail.startswith("["):
            typ, tail = typ + "*", ""
        decls.append(f"{typ} {name}{tail}")
        types.append(typ + tail)
        names.append(name)
    return decls, types, names


def late_classes(text):
    """name -> (bases, offset of the body, own code, data before the first virtual?) of each class."""
    code, out = blank(text), {}
    macros = {m[1]: (m[2], m[3]) for m in LATE_MACRO.finditer(text) if "virtual" in m[3]}
    macro = re.compile(r"\b(" + "|".join(macros) + r")\s*\(\s*(\w+)\s*\)\s*;?") if macros else None
    # `#define V void` style wrappers: a use inside a class is a virtual too
    plain = re.findall(r"#[ \t]*define[ \t]+(\w+)[^\n]*\bvirtual\b", text)
    word = re.compile(r"\b(?:" + "|".join(["virtual", "IG_MWCC_VT_HEADER", "TWIN_MWCC_VT_HEADER", *plain]) + r")\b")
    for m in LATE_HEAD.finditer(code):
        end, depth, own = m.end(), 1, []
        while depth and end < len(code):
            depth += {"{": 1, "}": -1}.get(code[end], 0)
            own.append(code[end] if depth == 1 else "\n" if code[end] == "\n" else " ")
            end += 1
        own = "".join(own)
        first = word.search(own)
        head = re.sub(r"\b(public|private|protected)\s*:", " ", own[:first.start()]) if first else ""
        data = any(s.strip() and "(" not in s and not re.match(r"\s*(typedef|static|enum|friend)\b|\s*(struct|class)\s+\w+\s*$", s)
                   for s in head.split(";"))
        bases = [re.findall(r"\w+", b)[-1] for b in (m[2] or "").split(",") if b.strip()]
        out[m[1]] = (bases, m.end(), own, first, data, macros, macro)
    return out


def late_vptr(text):
    """Give the classes whose vptr is not at 0 in retail an explicit one.

    They are views: none of them defines a virtual, the tables are retail data.
    """
    if not re.search(r"\bvirtual\b|:\s*(public\s+)?(" + "|".join(LATE_HEADERS or ["~"]) + r")\b", text):
        return text
    local = late_classes(text)

    def info(n):
        return local.get(n) or LATE_HEADERS.get(n)

    def poly(n):
        c = info(n)
        return bool(c) and (bool(c[3]) or any(map(poly, c[0])))

    def late(n):
        c = info(n)
        if not c:
            return False
        if c[0] and late(c[0][0]):
            return True
        return bool(c[3]) and not any(map(poly, c[0])) and (c[4] or bool(c[0] and info(c[0][0])))

    def expand(c, own=None):
        """The class body with the uses of its virtual-declaring macros expanded."""
        own, macros, macro = own or c[2], c[5], c[6]
        if not macro:
            return own
        return macro.sub(lambda u: re.sub(rf"\s*##\s*{macros[u[1]][0]}\b", u[2], macros[u[1]][1]).replace("\\\n", " ").rstrip("; ") + ";", own)

    def slots(n):
        """{(name, types): index} of a late class, bases first."""
        c = info(n)
        table = dict(slots(c[0][0])) if c[0] and late(c[0][0]) else {}
        for v in LATE_VIRTUAL.finditer(expand(c)):
            table.setdefault((v[2] or "~", tuple(late_params(v[3])[1])), 2 + len(table))
        return table

    edits, dtor = [], False
    for n, c in local.items():
        if not c[3] or not late(n):
            continue
        end, table = c[1] + len(c[2]), slots(n)
        body = NOT_CODE.sub(lambda m: re.sub(r"[^\n]", " ", m[0]) if m[0][0] == "/" else m[0], text[c[1]:end])
        body = expand(c, re.sub(r"^[ \t]*#[ \t]*(define|undef)\b(?:[^\n]*\\\n)*[^\n]*", "", body, flags=re.M))
        want = len(LATE_VIRTUAL.findall(expand(c)))
        if not want == len(LATE_VIRTUAL.findall(body)) == len(re.findall(r"\bvirtual\b", body)):
            print(f"gen_port: late vptr of {n} not converted: virtual not understood", file=sys.stderr)
            continue
        own_vptr = not (c[0] and late(c[0][0]))

        def forward(v):
            nonlocal own_vptr, dtor
            decls, types, names = late_params(v[3])
            ret, name = (v[1], v[2]) if v[2] else ("void", "_mwccDelete")
            if not v[2]:
                types, names, dtor = ["int"], ["1"], True
            slot = table[(v[2] or "~", tuple(types if v[2] else ()))]
            out = "void** _mwccVptr; " if own_vptr else ""
            own_vptr = False
            return (f"{out}{ret} {name}({', '.join(decls)}) {v[4] or ''} {{ return (({ret}(*)({', '.join(['void*', *types])}))"
                    f"_mwccVptr[{slot}])({', '.join(['(void*)this', *names])}); }}")
        edits.append((c[1], end, LATE_VIRTUAL.sub(forward, body)))
    for start, end, body in sorted(edits, reverse=True):
        lost = text[start:end].count("\n") - body.count("\n")
        assert lost >= 0, body
        text = text[:start] + body[:-1] + "\n" * lost + body[-1:] + text[end:]
    if dtor:
        text = re.sub(r"\bdelete (\w+);", r"if (\1) \1->_mwccDelete();", text)
    return text


def load_late_headers():
    for name in OVERLAY:
        target = ROOT / "include" / name
        for src in sorted(target.rglob("*.h")) if target.is_dir() else [target]:
            LATE_HEADERS.update(late_classes(src.read_text(errors="surrogateescape")))


def static_names(text):
    """Give a class's static `_Meta` its mwcc symbol name (`_Meta__13igNamedObject`)."""
    def run(m):
        cls = re.findall(r"\bclass (\w+)[^;{]*\{", text[:m.start()])[-1]
        return f'{m[1]} __asm__("_Meta__{len(cls)}{cls}");'
    return re.sub(r"(static igMetaObject\* _Meta);", run, text)


DYN_WHY = ("a virtual call on a member object: the host compiler takes the declared class for the real one and calls "
           "the method directly, the console reads the vtable")


def dynamic_calls(text):
    names = set(re.findall(r"\bvirtual\b[^;{}()]*?\b(\w+)\s*\(", text))
    if not names:
        return text
    return re.sub(r"(?<![\w.>])((?:\(\(\w+\*\)\s*\w+\)|\w+)(?:(?:->|\.)\w+)*)\.(%s)\(" % "|".join(sorted(names)),
                  r"port_dyn(\1).\2(", text)


def fix_layout(text):
    return static_names(vtable_headers(late_vptr(reverse_bitfields(text))))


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
    got = late_vptr("#define W(n) virtual int w##n(int);\nstruct L {\n    void* heap;\n    virtual void a(const char* s, int);\n"
                    "    W(1)\n    int tail;\n};\nstruct M : L { virtual void b(); virtual ~M(); };\nstruct N { virtual void c(); int d; };\n"
                    "void f(M* m) { delete m; }\n")
    for want in ("void* heap;\n    void** _mwccVptr; void a(const char* s, int _a1)  "
                 "{ return ((void(*)(void*, const char*, int))_mwccVptr[2])((void*)this, s, _a1); }",
                 "int w1(int _a0)  { return ((int(*)(void*, int))_mwccVptr[3])((void*)this, _a0); }",
                 "struct M : L { void b()  { return ((void(*)(void*))_mwccVptr[4])((void*)this); }",
                 "((void(*)(void*, int))_mwccVptr[5])((void*)this, 1)", "if (m) m->_mwccDelete();",
                 "struct N { virtual void c(); int d; };"):
        assert want in got, (want, got)
    code = "struct R { virtual f32 next(f32); };\nx = ((H*)g)->sub.next(1) + self->r.next(2) + p->next(3) + self->r.last(4);"
    assert dynamic_calls(code).endswith("x = port_dyn(((H*)g)->sub).next(1) + port_dyn(self->r).next(2) + p->next(3) "
                                        "+ self->r.last(4);"), dynamic_calls(code)
    got = static_names("class A;\nclass igB : public A {\n    static igMetaObject* _Meta;\n};\n")
    assert '_Meta __asm__("_Meta__3igB");' in got, got

    def shim(name, code):
        _, _, pat, repl, _ = next(s for s in SHIMS if s[0] == name)
        return re.sub(pat, repl, code)
    assert shim("net-endian", "v = (w >> 24) + (((w >> 8) & 0xFF00) + ((w << 8) & 0xFF0000) + (w << 24));") == "v = (w);"
    assert shim("libc-redecl", 'extern "C" char* strcpy(char* d, const char* s);\nextern "C" int strcpyx(int);\n') \
        == 'extern "C" int strcpyx(int);\n'
    assert shim("libm-double", 'extern f64 tan(f32 x);\nextern "C" f32 sin(f32);\ndouble cos(double);') \
        == 'extern double tan(double);\nextern "C" double sin(double);\ndouble cos(double);'
    assert shim("bus-clock", "x = *(volatile u32*)0x800000F8 / 4;") == "x = 162000000u / 4;"
    assert shim("u64-halves", "f(o, (unsigned int)(value >> 32),\n  (unsigned int)value);") \
        == "f(o, (unsigned int)value,\n  (unsigned int)(value >> 32));"
    assert shim("gfc-endian", "if (a && !d->read(h, vv.names, vv.n * sizeof(VVName))) return 3;") \
        == "if (a && !port_be32_read(d->read(h, vv.names, vv.n * sizeof(VVName)), vv.names, vv.n * sizeof(VVName))) return 3;"
    assert shim("ui-stream-endian", "memcpy(&v, r->cursor, 4); memcpy(name, r->cursor, 0x20);") \
        == "port_be32_copy(&v, r->cursor, 4); memcpy(name, r->cursor, 0x20);"
    assert "inner->count * 0xC" in shim("dct-endian", "TableInner* inner, s32 total) {\n    x;")
    assert shim("vv-handler-type", "    u8 type;\n    u8 pad[11];") \
        == "    u8 pad0[3];\n    u8 type;\n    u8 pad[8];"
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
    ("src/png", "config/GCNE7D/splits.txt", "png/"),
    ("src/zlib", "config/GCNE7D/splits.txt", "zlib/"),
    ("src/cri", "config/GCNE7D/splits.txt", "cri/"),
    ("src/rel", "config/GCNE7D/splits_rel.txt", "rel/"),
    ("src/auto", "config/GCNE7D/splits_rel.txt", "auto/"),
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
    for name, fix in (("dynamic-call", dynamic_calls), ("bitfield-order", reverse_bitfields), ("late-vptr", late_vptr),
                      ("vtable-header", vtable_headers),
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


# --- the game's own GX library ---------------------------------------------------
# Compiled as C++ against include/sdk, with the hardware behind it replaced by
# port/src/gx_host.cpp (port/README.md, "Graphics"). Unlike SHIMS, every row must
# apply to its file: a silent miss would leave a write to a hardware address.
# plus the matrices, the pad clamp and the engine's wheel functions at the end of an SI unit
GX_UNITS = ["src/sdk/gx", "src/sdk/mtx/mtx.c", "src/sdk/pad/Padclamp.c", "src/sdk/sdk_80086020.cpp"] + [f"src/sdk/sdk_{a}.cpp" for a in (
    "8018b3d8", "8018c064", "801912e0", "8019145c", "80191898", "80191a14",
    "80191b28", "80191b50", "80191ca4", "80192a14")]
GX_HEADERS = ["types.h", "dolphin/os.h", "dolphin/gx/GXVert.h", "dolphin/gx/GXStruct.h",
              "dolphin/os/OSFastCast.h"]
GX_SHIMS = [  # (file name, search regex, replacement)
    ("types.h", r"typedef unsigned long size_t;", ""),
    # variables at fixed addresses, defined by every unit that includes it
    ("os.h", r"(?m)^(.*) AT_ADDRESS\(.*\);", r"extern \1;"),
    ("GXVert.h", r"#define GXWGFifo .*", "static PortFifo GXWGFifo;"),
    # The PowerPC ABI passes a struct by address, and callers in the game declare these
    # parameters as pointers; a class with a destructor is passed by address on the host too.
    ("GXStruct.h", r"typedef struct (_GXColor(?:S10)?) \{[^}]*(?=\})", r"\g<0>  ~\1() {}\n"),
    # psq_st saturates
    ("OSFastCast.h", r"asm \{\s*psq_st inF[^}]*OS_FASTCAST_S16[^}]*\}",
     "out = inF >= 32767.0f ? 32767 : inF <= -32768.0f ? -32768 : (s16)inF;"),
    ("OSFastCast.h", r"asm \{\s*psq_st inF[^}]*OS_FASTCAST_U8[^}]*\}",
     "out = inF >= 255.0f ? 255 : inF > 0.0f ? (u8)inF : 0;"),
    # only the two GX callbacks at the end of this CARD unit
    ("sdk_8018b3d8.cpp", r'(?s)(extern "C" \{\n).*(?=// GX default texture)', r"\1"),
    ("sdk_80086020.cpp", r'(?s)^.*(typedef struct SteeringTuning \{.*?\} SteeringTuning;).*(?=extern "C" void fn_800866C8)',
     r"#include <dolphin/types.h>\nvoid fn_800E421C(void*, s32);\nvoid fn_800E4238(void*, f32);\n\1\n"),
    ("sdk_8018c064.cpp", r"\(void\*\)|OSPhysicalToUncached\(0x0C00(\d)000\)",
     lambda m: f"port_gx_regs[{m[1]}]" if m[1] else m[0]),
    ("sdk_8018c064.cpp", r"#define FifoObj .*", "static GXFifoObj FifoObj;\nextern u32 port_gx_regs[5][64];"),
    ("sdk_8018c064.cpp", r"\n    EnableWriteGatherPipe\(\);", ""),
    ("sdk_8018c064.cpp", r"\bOS_BUS_CLOCK\b", "162000000u"),
    # the write pointer is the host writer's, and only a FIFO other than the
    # GP's (a display list) goes to the game's memory
    ("GXFifo.c", r"OSPhysicalToCached\(__piReg\[3\]\)", "CPUFifo->base"),
    ("GXFifo.c", r"OSPhysicalToCached\(__piReg\[4\]\)", "CPUFifo->top"),
    ("GXFifo.c", r"OSPhysicalToCached\(__piReg\[5\] & 0xFBFFFFFF\)", "port_fifo_wrptr(CPUFifo->wrPtr)"),
    ("GXFifo.c", r"if \(CPUFifo == GPFifo\) \{", r"\g<0> port_fifo_target(0, 0, 0);"),
    ("GXFifo.c", r"__GXWriteFifoIntEnable\(GX_FALSE, FALSE\);",
     r"\g<0> port_fifo_target(realFifo->base, realFifo->size, realFifo->wrPtr);"),
    ("GXFifo.c", r"extern u32\* __piReg;", r"""\g<0>
void* port_fifo_wrptr(void* gp);
void port_fifo_target(void* base, u32 size, void* wrPtr);"""),
    ("GXMisc.c", r"\(volatile u32\*\)0xCC003000", "__piReg"),
    ("GXMisc.c", r"u16 token = __peReg\[7\];", r"extern void port_gx_poll(void); port_gx_poll(); \g<0>"),
    ("GXInit.c", r"extern GXTexRegion\* __GXDefaultTexRegionCallback", r"""void GXClearBoundingBox(void);
void GXPokeColorUpdate(GXBool);
void GXPokeDither(GXBool);
void GXPokeBlendMode(GXBlendMode, GXBlendFactor, GXBlendFactor, GXLogicOp);
\g<0>"""),
    ("GXTransform.c", r"asm \{[^}]*psq_l[^}]*\}", "for (int i = 0; i < 6; i++) dest[i] = src[i];"),
    ("GXLight.c", r"\bsqrtf\b", "gx_sqrtf"),
    # a GXColor read as one word: r is the top byte
    ("GXLight.c", r"\*\(u32\*\)&obj->Color = \*\(u32\*\)&color;",
     "*(u32*)&obj->Color = port_load_be32(&color);"),
    ("GXLightChan.c", r"\(\*\(\(u32\*\)&\(color\)\)\)", "((u32)port_load_be32(&(color)))"),
]


def gx_shim(name, text):
    for file, pat, repl in GX_SHIMS:
        if file == name:
            text, n = re.subn(pat, repl, text)
            if not n:
                raise SystemExit(f"gen_port.py: the GX shim /{pat}/ does not apply to {name} any more")
    return text


def make_gx(gen):
    """Writes the GX sources and headers under gen/gx; returns (sources, include dir)."""
    def put(dest, body):
        dest.parent.mkdir(parents=True, exist_ok=True)
        if not dest.exists() or dest.read_text() != body:
            dest.write_text(body)

    inc = gen / "gx/inc"
    for name in GX_HEADERS:
        src = ROOT / "include/sdk" / name
        put(inc / name, f'#line 1 "{src}"\n' + gx_shim(src.name, src.read_text()))
    sources = []
    for unit in GX_UNITS:
        path = ROOT / unit
        for src in sorted(path.glob("*.c")) if path.is_dir() else [path]:
            dest = gen / "gx" / (src.name + ".cpp" if src.suffix == ".c" else src.name)
            # C linkage for all; host headers first, outside of it
            put(dest, f'#include <math.h>\nextern "C" {{\n#line 1 "{src}"\n'
                      + gx_shim(src.name, src.read_text()) + "\n}\n")
            sources.append(dest)
    return sources, inc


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
    cmd = [cc, *flags, "-fsyntax-only", "-include", str(prelude), f"-I{inc}", "-idirafter", ".", "-idirafter", "include",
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
    load_late_headers()
    make_overlay(inc)
    gx_sources, gx_inc = make_gx(gen)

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
        f.write(f'set(PORT_GX_INC "{gx_inc}")\n')
        f.write("set(PORT_GX_SOURCES\n" + "".join(f'  "{p}"\n' for p in gx_sources) + ")\n")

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
    for name, why in [(s[0], s[4]) for s in SHIMS] + [("dynamic-call", DYN_WHY), ("bitfield-order", BITFIELD_WHY), ("late-vptr", LATE_WHY),
                                                       ("vtable-header", VTABLE_WHY),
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
