#!/usr/bin/env python3
"""Differential fuzz of ppc2c output: retail code against its translation.

    python3 tools/ppc2c_probe/fuzz.py

Takes leaf functions without external references, runs the retail
instructions under qemu-ppc (big endian) and the translated C natively
(little endian) on the same generated memory words and arguments, and compares
the results. Two groups: functions that only access memory in 32 bits, and
functions with 8/16-bit accesses. Needs qemu-ppc (Debian: qemu-user) in PATH
or in $QEMU_PPC, and ppc2c (see classify.py). Output in build/ppc2c_probe/.
"""
import collections
import concurrent.futures
import os
import random
import re
import shutil
import subprocess
import sys

os.environ["PPC2C_FMA"] = "0"  # fused float ops round like the hardware
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.dont_write_bytecode = True
from classify import CRASHWOC, ROOT, Stub, hazards, load, ppc2c  # noqa: E402

QEMU = os.environ.get("QEMU_PPC") or shutil.which("qemu-ppc")
if not QEMU:
    sys.exit("qemu-ppc not found: install qemu-user or set QEMU_PPC")

BYTES = re.compile(r"^/\* ([0-9A-F]{8}) [0-9A-F]{8}  ((?:[0-9A-F]{2} ){4})\*/")
raw = {}
for asm in ("build/GCNE7D/asm", "build/GCNE7D/main_rel/asm"):
    for d, _, files in os.walk(os.path.join(ROOT, asm)):
        for fn in files:
            if not fn.endswith(".s"):
                continue
            cur = None
            for line in open(os.path.join(d, fn), errors="replace"):
                if line.startswith(".fn "):
                    cur = line[4:].split(",")[0].strip()
                    words = []
                elif line.startswith(".endfn"):
                    if cur:
                        raw[cur] = words
                    cur = None
                elif cur:
                    m = BYTES.match(line)
                    if m:
                        words.append("0x" + m.group(2).replace(" ", ""))

PRIV = re.compile(r"^(mf(?!lr|ctr|cr|fs)|mt(?!lr|ctr|cr|fs)|sc$|sync|isync|dcb|icb|rfi|tw|psq|ps_|lwarx|stwcx|eieio)")


def eligible(f):
    if len(f.insns) < 6:
        return False
    stores = reads = False
    for _, mn, ops in f.insns:
        base = mn.rstrip(".+-")
        if "@" in ops or PRIV.match(base) or base in ("bl", "bctr", "bctrl", "blrl"):
            return False
        if base.startswith("b") and base != "blr" and not base.endswith("lr") and ".L_" not in ops:
            return False
        if re.match(r"^(lfd|stfd)", base) and "(r1)" not in ops:
            return False  # a double in memory has another word order
        if re.match(r"^(st|l[bhwf])", base) and "(r1)" not in ops:
            reads = True
        if re.match(r"^st", base) and "(r1)" not in ops:
            stores = True
    return reads or stores


funcs = {}
for asm in ("build/GCNE7D/asm", "build/GCNE7D/main_rel/asm"):
    funcs.update(load(os.path.join(ROOT, asm)))
groups = collections.defaultdict(list)
for name, f in sorted(funcs.items()):
    if not eligible(f) or len(raw.get(name, ())) != len(f.insns):
        continue
    h = hazards(f)
    kind = "narrow" if h["pointer"] or h["rlwimi"] else "word"
    groups[kind].append(f)
rng = random.Random(1)
chosen = []
for kind in ("word", "narrow"):
    g = groups[kind]
    print("%s: %d eligible leaf functions" % (kind, len(g)))
    chosen += [(kind, f) for f in rng.sample(g, min(len(g), 700))]

cx = Stub(funcs)
code, keep = [], []
for kind, f in chosen:
    before = len(cx.errors)
    try:
        text = ppc2c.FnTr(cx, f).translate()
    except Exception:
        continue
    if len(cx.errors) != before:
        continue
    code.append(text)
    keep.append((kind, f))

out = os.path.join(ROOT, "build/ppc2c_probe")
os.makedirs(out, exist_ok=True)
with open(out + "/table_host.c", "w") as o:
    o.write('#include "ppc_rt.h"\n')
    o.write("".join("void rec_%s(void);\n" % ppc2c.mangle(f) for _, f in keep))
    o.write("\n".join(code))
    o.write("void (*const table[])(void) = {\n%s};\n" % "".join("rec_%s,\n" % ppc2c.mangle(f) for _, f in keep))
with open(out + "/table_ppc.s", "w") as o:
    o.write("""    .text
    .global call_fn
call_fn:
    stwu 1,-176(1)
    mflr 0
    stw 0,180(1)
    stw 30,8(1)
    stw 31,12(1)
    mr 30,4
    mr 31,5
    mtctr 3
    lfd 1,0(31)
    lfd 2,8(31)
    lfd 3,16(31)
    lfd 4,24(31)
    lwz 3,0(30)
    lwz 4,4(30)
    lwz 5,8(30)
    lwz 6,12(30)
    lwz 7,16(30)
    lwz 8,20(30)
    li 0,0
    li 9,0
    li 10,0
    li 11,0
    li 12,0
    bctrl
    stw 3,0(30)
    stfd 1,0(31)
    lwz 30,8(1)
    lwz 31,12(1)
    lwz 0,180(1)
    mtlr 0
    addi 1,1,176
    blr
""")
    for i, (_, f) in enumerate(keep):
        o.write("f%d:\n" % i + "".join("    .long %s\n" % w for w in raw[f.name]))
    o.write("    .section .rodata\n    .global table\ntable:\n")
    o.write("".join("    .long f%d\n" % i for i in range(len(keep))))


def sh(*cmd):
    r = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True)
    if r.returncode:
        sys.exit(" ".join(cmd) + "\n" + r.stdout[-3000:] + r.stderr[-3000:])


rt = str(CRASHWOC / "port/include")
sh("gcc", "-O1", "-w", "-fno-strict-aliasing", "-ffp-contract=off", "-no-pie", "-DHOST", "-I" + rt,
   HERE + "/driver.c", out + "/table_host.c", "-o", out + "/host", "-lm")
binu = "build/tools/binutils/powerpc-eabi-"
sh("build/tools/wibo", "build/compilers/GC/2.7/mwcceppc.exe", "-nodefaults", "-proc", "gekko", "-fp", "hardware",
   "-Cpp_exceptions", "off", "-O4", "-sdata", "0", "-sdata2", "0", "-lang=c++", "-c", HERE + "/driver.c",
   "-o", out + "/driver.o")
sh(binu + "as", "-mregnames", "-mgekko", "tools/arena_diff/start.s", "-o", out + "/start.o")
sh(binu + "as", "-mgekko", out + "/table_ppc.s", "-o", out + "/table.o")
sh(binu + "ld", "-o", out + "/retail", "-e", "_start", out + "/start.o", out + "/driver.o", out + "/table.o")
print("compiled %d translated functions" % len(keep))


def trials(cmd, i):
    """trial -> result line; None where the process crashed or hung"""
    res, start = {}, 0
    while start < 8:
        try:
            r = subprocess.run(cmd + [str(i), str(start)], capture_output=True, text=True, timeout=3)
            lines, bad = r.stdout.splitlines(), r.returncode != 0
        except subprocess.TimeoutExpired as ex:
            lines, bad = (ex.stdout or b"").decode().splitlines(), True
        for line in lines:
            if len(line) >= 44:
                res[int(line[:8], 16)] = line
        start += len(lines)
        if not bad:
            break
        res[start] = None
        start += 1
    return res


def compare(i):
    a = trials([QEMU, out + "/retail"], i)
    b = trials([out + "/host"], i)
    both = [t for t in range(8) if a.get(t) and b.get(t)]
    diff = [t for t in both if a[t] != b[t]]
    one = [t for t in range(8) if bool(a.get(t)) != bool(b.get(t))]
    return len(both), diff, one, [(a.get(t), b.get(t)) for t in diff[:1]]


with concurrent.futures.ThreadPoolExecutor(os.cpu_count()) as ex:
    results = list(ex.map(compare, range(len(keep))))

for kind in ("word", "narrow"):
    idx = [i for i, (k, _) in enumerate(keep) if k == kind]
    ran = [i for i in idx if results[i][0]]
    same = [i for i in ran if not results[i][1] and not results[i][2]]
    print("%s: %d functions, %d ran at least one trial on both sides; identical %d (%.1f%%), differ %d; %d trials compared"
          % (kind, len(idx), len(ran), len(same), 100.0 * len(same) / max(len(ran), 1), len(ran) - len(same),
             sum(results[i][0] for i in ran)))
    bad = [i for i in ran if i not in set(same)]
    for i in sorted(bad, key=lambda i: len(keep[i][1].insns))[:8]:
        print("    %s (%d insns) diff trials %s, one side only %s %s"
              % (keep[i][1].name, len(keep[i][1].insns), results[i][1], results[i][2], results[i][3]))
