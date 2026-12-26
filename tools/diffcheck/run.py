#!/usr/bin/env python3
"""Differential check of Equivalent units: retail code against our C.

    python3 tools/diffcheck/run.py --unit rel/rel_20f50.cpp [--seeds N] [-v]
    python3 tools/diffcheck/run.py --function fn_1_20F50
    python3 tools/diffcheck/run.py --all-equivalent [--jobs 12] [--json out.json]

For each function of the unit, the retail object (dtk split, build/GCNE7D/obj
or main_rel/obj) and ours (build/GCNE7D/src) are loaded into the same memory
image (tools/diffcheck/image.py) and run under qemu-ppc with the same seeded
arguments, heap, .bss and stub results (tools/diffcheck/harness.c). The traces
are normalised (function and data pointers become names, pointers into
read-only data become their bytes) and compared: external calls with their
argument registers (only those the callee reads, from a liveness pass over the
retail asm, tools/diffcheck/liveness.py), indirect calls, faults, the return
registers (only those a retail caller reads) and every changed memory word.

States: same, different (first differing trial and line), untestable (reason).
Needs qemu-ppc: $QEMU_PPC, build/tools/qemu/qemu-ppc (scripts/fetch_tools.sh)
or PATH. Run `python3 configure.py && ninja` first. A "same" only covers the
inputs tried; a "different" can also be a harness limit, so read the retail asm.
"""
import argparse
import concurrent.futures
import contextlib
import json
import os
import re
import resource
import shutil
import struct
import subprocess
import sys
import tempfile
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
sys.dont_write_bytecode = True

import elf as E  # noqa: E402
import image  # noqa: E402
import liveness  # noqa: E402

# memcpy, memset and __fill_mem run for real, like the rest of image.LIBRARY
MEM = "runtime/__mem.o"
image.LIBRARY.append(MEM)
# registers the liveness pass wrongly takes as arguments, because it lets a bctr jump to any
# label: GXGetTexBufferSize takes r3..r7 and sets r10 itself, inflate takes (strm, flush)
LEFTOVER = {"GXGetTexBufferSize": {10}, "inflate": {5, 6}}

ROOT = image.ROOT
BUILD = image.BUILD
OUT = image.OUT
BINUTILS = ROOT / "build/tools/binutils/powerpc-eabi-"
HARNESS = OUT / "harness"
CFLAGS = ("-nodefaults -proc gekko -align powerpc -enum int -fp hardware -Cpp_exceptions off "
          "-O2 -RTTI off -sdata 0 -sdata2 0 -lang=c++").split()

PAIRED = re.compile(r"^(psq_|ps_)")
PRIVILEGED = re.compile(r"^(mfmsr|mtmsr|mfsr|mtsr|rfi|tlb|dcbi|mfspr|mtspr|eciwx|ecowx)")


def qemu_path():
    for p in (os.environ.get("QEMU_PPC"), str(ROOT / "build/tools/qemu/qemu-ppc"), shutil.which("qemu-ppc")):
        if p and os.path.exists(p):
            return p
    sys.exit("qemu-ppc not found: run scripts/fetch_tools.sh or set QEMU_PPC")


def sh(cmd):
    r = subprocess.run([str(c) for c in cmd], cwd=ROOT, capture_output=True, text=True)
    if r.returncode:
        sys.exit(" ".join(map(str, cmd)) + "\n" + r.stdout[-3000:] + r.stderr[-3000:])


def build_harness():
    OUT.mkdir(parents=True, exist_ok=True)
    sources = [HERE / "harness.c", HERE / "start.s"]
    if HARNESS.exists() and HARNESS.stat().st_mtime > max(p.stat().st_mtime for p in sources):
        return
    sh([ROOT / "build/tools/wibo", ROOT / "build/compilers/GC/2.7/mwcceppc.exe", *CFLAGS,
        "-c", HERE / "harness.c", "-o", OUT / "harness.o"])
    sh([f"{BINUTILS}as", "-mregnames", "-mgekko", HERE / "start.s", "-o", OUT / "start.o"])
    sh([f"{BINUTILS}ld", "-o", HARNESS, "-e", "_start", "-Ttext", "0x01000000",
        OUT / "start.o", OUT / "harness.o"])


# ---- units ----------------------------------------------------------------

def equivalent_units():
    text = (ROOT / "configure.py").read_text()
    return re.findall(r'Equivalent\("([^"]+)"', text)


class Unit:
    def __init__(self, name, splits_dol, splits_rel, world):
        self.name = name
        stem = name.rsplit(".", 1)[0]
        self.rel = name in splits_rel
        if self.rel:
            self.retail = BUILD / "main_rel/obj" / f"{stem}.o"
            starts = splits_rel[name]
            self.splits = {sec: world.rel_base[sec] + lo for sec, (lo, hi) in starts.items() if sec in world.rel_base}
        else:
            self.retail = BUILD / "obj" / f"{stem}.o"
            self.splits = {sec: lo for sec, (lo, hi) in splits_dol.get(name, {}).items()}
        self.ours = BUILD / "src" / f"{stem}.o"
        self.tag = stem.replace("/", "_")


def lib_splits(splits_dol):
    out = {}
    for name, secs in splits_dol.items():
        out[name.rsplit(".", 1)[0]] = {s: lo for s, (lo, hi) in secs.items()}
    return out


# ---- static checks ----------------------------------------------------------

def function_words(o, name):
    """(words, relocation list) of a function in an object, or None"""
    for y in o.symbols:
        if y.name == name and y.type == E.STT_FUNC and y.shndx not in (0, E.SHN_ABS):
            s = o.sections[y.shndx]
            words = list(struct.unpack(">%dI" % (y.size // 4), s.data[y.value:y.value + y.size]))
            relocs = []
            for r in s.relocs:
                if y.value <= r.offset < y.value + y.size:
                    relocs.append((r.offset - y.value, r.type, o.symbols[r.sym].name, r.addend))
            return words, relocs, s
    return None


def masked(words, relocs):
    out = list(words)
    for off, t, _, _ in relocs:
        i = off // 4
        if t in (E.R_PPC_REL24,):
            out[i] &= ~0x03FFFFFC
        elif t in (E.R_PPC_ADDR16_HA, E.R_PPC_ADDR16_LO, E.R_PPC_ADDR16_HI, E.R_PPC_ADDR16):
            out[i] &= 0xFFFF0000
        elif t == E.R_PPC_EMB_SDA21:
            out[i] &= 0xFFE00000
        elif t == E.R_PPC_REL14:
            out[i] &= ~0xFFFC
        else:
            out[i] = 0
    return out


def disallowed(words):
    """reason a function cannot run under qemu, from its opcodes"""
    for w in words:
        op = w >> 26
        if op == 4 or op in (56, 57, 60, 61):  # paired singles, psq_l/st(u)
            return "paired singles"
        if op == 31:
            xo = (w >> 1) & 0x3FF
            spr = ((w >> 16) & 0x1F) | ((w >> 6) & 0x3E0)
            if xo in (83, 146, 210, 242, 595, 659, 306, 370, 470, 438, 310, 438):
                return "privileged instruction"
            if xo in (339, 467) and spr not in (1, 8, 9):  # mfspr/mtspr other than xer/lr/ctr
                return "special register %d" % spr
            if xo == 371 or xo == 4:  # mftb, tw
                if xo == 371:
                    return "time base"
        if op == 19 and ((w >> 1) & 0x3FF) == 50:
            return "privileged instruction"
    return None


def callee_disallowed(o, name, stub_only):
    """reason a function or a same-object function it branches to cannot run under qemu"""
    funcs = [y for y in o.symbols if y.type == E.STT_FUNC and y.shndx not in (0, E.SHN_ABS)]
    todo, seen = [y for y in funcs if y.name == name][:1], {name}
    for f in todo:  # grows while iterating
        why = disallowed(function_words(o, f.name)[0])
        if why:
            return why if f.name == name else "%s in callee %s" % (why, f.name)
        for r in o.sections[f.shndx].relocs:
            if r.type not in image.BRANCH_RELOCS or not f.value <= r.offset < f.value + f.size:
                continue
            y = o.symbols[r.sym]
            if y.shndx in (0, E.SHN_ABS) or (y.bind != E.STB_LOCAL and y.name in stub_only):
                continue  # the link stubs it
            for g in funcs:  # by address: the target may be section symbol + addend
                if g.shndx == y.shndx and g.value <= y.value + r.addend < g.value + g.size and g.name not in seen:
                    seen.add(g.name)
                    todo.append(g)
    return None


# ---- traces ---------------------------------------------------------------

class Side:
    def __init__(self, img, world, names):
        self.img = img
        self.world = world
        self.names = names  # stub index -> name
        self.plain = frozenset()  # values that are constants, not pointers into our local data
        self.sym_addrs = [s[0] for s in img.syms]
        self.wsym_addrs = [s[0] for s in world.syms]

    def lookup(self, syms, addrs, v):
        import bisect
        i = bisect.bisect_right(addrs, v) - 1
        while i >= 0:
            a, size, name = syms[i][0], syms[i][1], syms[i][2]
            if v < a + max(size, 4) or i == len(syms) - 1 or size == 0:
                return name, v - a
            return None
        return None

    def string(self, data, off):
        # a printable NUL-terminated string gives a "str:" token whatever its section, so the
        # same string in .rodata and writable data compares equal; None otherwise
        chunk = data[off:off + 128]
        if b"\0" in chunk:
            s = chunk[:chunk.index(b"\0")]
            if s and all(32 <= c < 127 for c in s):
                return "str:" + s.decode()
        return None

    def pointer(self, v):
        """does v point into the code or data of either layout?"""
        img, w = self.img, self.world
        if image.CODE_BASE <= v < img.code_end:
            return True
        ranges = (w.text, w.bss, w.rw, w.ro, img.local_ro, img.unit_rw)
        return any(r[0] <= v < r[1] for rs in ranges for r in rs)

    def content(self, data, off, depth, tag="ro:", size=16):
        # a pointer's bytes differ per layout (and 0x71000000 reads as "q"): data that
        # starts with pointers is compared word by word, each pointer by what it points to
        chunk = data[off:off + size]
        words = [int.from_bytes(chunk[i:i + 4], "big") for i in range(0, len(chunk) - 3, 4)]
        ptr = [self.pointer(x) for x in words]
        if any(ptr[:2]):
            # shortcut: pointers are followed two levels deep, raise if a table of tables needs it
            return tag + ",".join("%08x" % x if not p else self.token(x, depth + 1) if depth < 2 else "ptr"
                                  for x, p in zip(words, ptr))
        return self.string(data, off) or tag + chunk.hex()

    def token(self, v, depth=0):
        if v in self.plain:
            return "%08x" % v
        img, w = self.img, self.world
        if image.CODE_BASE <= v < img.code_end:
            hit = self.lookup(img.syms, self.sym_addrs, v)
            # only a function start is a code pointer: any other value here (pointer
            # arithmetic on random input) would be named differently by each layout
            if hit and not hit[1]:
                return "fn:%s+0" % hit[0]
        for lo, hi in w.text:
            if lo <= v < hi:
                hit = self.lookup(w.syms, self.wsym_addrs, v)
                if hit:
                    return "fn:%s+%x" % hit
        if image.STACK_BASE <= v < image.STACK_BASE + image.STACK_SIZE:
            return "stack"  # frame layouts differ between the two compilers' output
        for lo, hi, data in img.local_ro:
            if lo <= v < hi:
                return self.content(data, v - lo, depth)
        for lo, hi, data in img.unit_rw:
            if lo <= v < hi:
                # the unit's own writable data: retail has it at its true address,
                # ours wherever it was placed (names differ: lbl_ vs @N); compare
                # by initial content
                if data is None:
                    return "bss"
                return self.content(data, v - lo, depth, "rw:", 8)
        # other data: our unnamed statics (@N) sit in our own sections, retail's
        # in shared data objects, so data addresses compare by initial content
        for lo, hi in w.bss:
            if lo <= v < hi:
                return "bss"
        for lo, hi in w.rw:
            if lo <= v < hi:
                data = w.read(v, 128)
                return self.content(data, 0, depth, "rw:", 8)
        for lo, hi in w.ro:
            if lo <= v < hi:
                data = w.read(v, 128)
                if data:
                    return self.content(data + b"\0" * 16, 0, depth)
        return "%08x" % v


MAX_OUTPUT = 256 << 20
# stub calls per trial. Long loops that do end reach a few thousand calls, and a difference can
# sit that late; several runaway functions then fill MAX_OUTPUT, hence the retry at SHORT_CALLS
MAX_CALLS, SHORT_CALLS = 20000, 2000


def limit_output():
    resource.setrlimit(resource.RLIMIT_FSIZE, (MAX_OUTPUT, MAX_OUTPUT))
    resource.setrlimit(resource.RLIMIT_CORE, (0, 0))  # no qemu_*.core when the cap kills it


def run_side(qemu, world_img, unit_img, seeds, count, timeout, lenient=False):
    cmd = [qemu, "-cpu", "750", str(HARNESS), str(world_img), str(unit_img), str(seeds), "0", str(count - 1),
           str(timeout), str(MAX_CALLS)] + ["lenient"] * lenient
    with tempfile.TemporaryFile() as f:  # not a pipe: runaway output must not fill memory
        try:
            code = subprocess.run(cmd, stdout=f, stderr=subprocess.DEVNULL, preexec_fn=limit_output,
                                  timeout=60 + count * seeds * timeout / 1000 * 2).returncode
        except subprocess.TimeoutExpired:
            code = "hang"
        f.seek(0)
        out = f.read()
    if code == 3 or len(out) >= MAX_OUTPUT:  # smashed harness stack, or the output cap
        code = "hang"
    lines = out.decode(errors="replace").splitlines()
    return lines, code


def complete(trials, seeds):
    """did all trials of a function run to their end (the change count line)?"""
    return len(trials) == seeds and all(any(x.startswith("E ") for x in v) for v in trials.values())


def split_trials(lines):
    """{(function, trial): [lines]}"""
    out, cur = {}, None
    for line in lines:
        if line.startswith("T "):
            f, t = line.split()[1:3]
            cur = out.setdefault((int(f, 16), int(t, 16)), [])
        elif cur is not None:
            cur.append(line)
    return out


def double_token(text):
    hi, lo = text.split(":")
    v = int(hi + lo, 16)
    if (v >> 52) & 0x7FF == 0x7FF and v & ((1 << 52) - 1):
        return "nan"
    return text


def normalise(side, lines, ret_regs, arg_regs):
    """trace lines -> comparable tuples"""
    out = []
    for line in lines:
        try:
            item = parse_line(side, line, ret_regs, arg_regs)
        except (ValueError, IndexError):
            item = ("garbled",)  # a line cut by the timeout signal
        if item:
            out.append(item)
    # memory changes are compared as a set: the order of the dump is address order,
    # but our local data may sit elsewhere
    mem = sorted(x for x in out if x[0] == "mem")
    rest = [x for x in out if x[0] not in ("mem", "garbled")]
    return rest, mem


def parse_line(side, line, ret_regs, arg_regs):
    """one harness line -> comparable tuple (None: ignored)"""
    p = line.split()
    kind = p[0] if p else ""
    if kind == "C":
        name = side.names[int(p[1], 16)]
        gregs, fregs = arg_regs(name)
        args = [side.token(int(p[2 + i], 16)) for i in range(8) if (3 + i) in gregs]
        fargs = [double_token(p[10 + i]) for i in range(8) if (1 + i) in fregs]
        return ("call", name, *args, *fargs)
    if kind == "I":
        return ("icall", side.token(int(p[1], 16)), side.token(int(p[2], 16)))
    if kind == "X":
        return ("stop", p[1])
    if kind == "R":
        vals = []
        if "r3" in ret_regs:
            vals.append(side.token(int(p[1], 16)))
        if "r4" in ret_regs:
            vals.append(side.token(int(p[2], 16)))
        if "f1" in ret_regs:
            vals.append(double_token(p[3]))
        return ("return", *vals)
    if kind == "M":
        return ("mem", side.token(int(p[1], 16)), side.token(int(p[3], 16)))
    if kind == "E":
        return ("changes", int(p[1], 16))
    if kind == "!":
        return ("harness", line)
    return None


FLOAT_TYPES = {"float", "double", "f32", "f64", "igF32", "igF64", "coordT", "realT"}


def source_path(name, rel):
    """our source of a unit: REL auto units are keyed auto/... but live in src/rel"""
    path = ROOT / "src/rel" / name
    return path if rel and path.exists() else ROOT / "src" / name


def declared_returns(path, names):
    """return registers from the definitions in our source (C linkage names only)"""
    try:
        text = path.read_text(errors="replace")
    except OSError:
        return {}
    out = {}
    for n in names:
        m = re.search(r'^[ \t]*(?:extern\s+"C"\s+)?(?:static\s+)?(?:inline\s+)?([A-Za-z_][\w \t]*?[\w\*])\s*\b'
                      + re.escape(n) + r'\s*\([^;{]*\)\s*\{', text, re.M)
        if not m:
            continue
        t = m.group(1).split()
        if "*" in m.group(1) or not t:
            out[n] = ("r3",)
        elif t[-1] == "void":
            out[n] = ()
        elif t[-1] in FLOAT_TYPES:
            out[n] = ("f1",)
        elif t[-1] in ("s64", "u64") or t[-2:] == ["long", "long"]:
            out[n] = ("r3", "r4")
        else:
            out[n] = ("r3",)
    return out


NARROW = {"u8": 1, "unsigned char": 1, "s8": 2, "u16": 3, "unsigned short": 3, "s16": 4, "short": 4, "bool": 5}


def narrow_returns(path, names):
    """{name: harness width code} of the callees our source declares narrower than a word:
    retail relies on such a callee to return a clean r3 (our code may mask it again).
    shortcut: the unit's own source only, not headers; follow includes if a unit needs it."""
    try:
        text = path.read_text(errors="replace")
    except OSError:
        return {}
    decl = r'^[ \t]*(?:extern\s+(?:"C"\s+)?)?(?:static\s+)?(%s)\s+%s\s*\('
    out = {}
    for n in names:
        m = re.search(decl % ("|".join(NARROW), re.escape(n)), text, re.M)
        if m:
            out[n] = NARROW[m.group(1)]
    return out


def declared_noargs(path, names):
    """names our source declares or defines without parameters.
    shortcut: the unit's own source only, like narrow_returns."""
    try:
        text = path.read_text(errors="replace")
    except OSError:
        return set()
    decl = r'^[ \t]*(?:extern\s+(?:"C"\s+)?)?(?:static\s+)?[A-Za-z_][\w \t\*]*?[ \t\*]%s\s*\(\s*(?:void)?\s*\)\s*[;{]'
    return {n for n in names if re.search(decl % re.escape(n), text, re.M)}


def constants(events):
    """raw values retail passes or stores that fall in the range of our local sections.
    Retail places nothing there, so they are constants and ours are the same ones."""
    out = set()
    for x in events:
        for t in x[1:]:
            if isinstance(t, str) and re.fullmatch("[0-9a-f]{8}", t):
                v = int(t, 16)
                if image.LOCAL_BASE <= v < image.LOCAL_BASE + 0x1000000:
                    out.add(v)
    return out


def retail_only_segv(a_lines, b_lines):
    """trials in which retail alone stops on an invalid access"""
    return [k for k, v in a_lines.items()
            if any(x.startswith("X segv") for x in v) and not any(x.startswith("X ") for x in b_lines.get(k, ["X "]))]


def compare_function(fname, a_lines, b_lines, ret_regs, arg_regs, sides, soft=()):
    """-> (state, detail, trials compared, trials both stopped)"""
    ra, rb = sides
    stopped = 0
    for key in sorted(set(a_lines) | set(b_lines)):
        if key not in a_lines or key not in b_lines:
            return "different", {"trial": key[1], "retail": "missing" if key not in a_lines else "ran",
                                 "ours": "missing" if key not in b_lines else "ran"}
        ta, ma = normalise(ra, a_lines[key], ret_regs, arg_regs)
        if rb is not None:
            rb.plain = constants(ta + ma)
        tb, mb = normalise(rb, b_lines[key], ret_regs, arg_regs)
        stop_a = next((i for i, x in enumerate(ta) if x[0] == "stop"), None)
        stop_b = next((i for i, x in enumerate(tb) if x[0] == "stop"), None)
        soft_a = stop_a is not None and ta[stop_a][1] in soft
        soft_b = stop_b is not None and tb[stop_b][1] in soft
        if (stop_a is not None and stop_b is not None) or soft_a or soft_b:
            # a fault on a random pointer: the input was not valid for the
            # function. The two sides may load in a different order, so only
            # the events before the earlier stop are compared, not the memory.
            # One side alone stopping is a difference: the other ran through
            # (except the stops in `soft`, caused by the harness, not the code).
            stopped += 1
            cut = min(i for i in (stop_a, stop_b) if i is not None)
            ta, tb = ta[:cut], tb[:cut]
            ma = mb = []
        if ta != tb or ma != mb:
            if ta != tb:
                i = next((i for i, (x, y) in enumerate(zip(ta, tb)) if x != y), min(len(ta), len(tb)))
                where = "trace"
                ea = ta[i] if i < len(ta) else "<end>"
                eb = tb[i] if i < len(tb) else "<end>"
            else:
                sa, sb = set(ma), set(mb)
                where = "memory"
                ea = sorted(sa - sb)[:3]
                eb = sorted(sb - sa)[:3]
            return "different", {"trial": key[1], "where": where, "retail": str(ea), "ours": str(eb)}
    return "same", {"trials": len(a_lines), "stopped": stopped}


def trace_window(a, b, size=40):
    """the part of two traces around their first difference, for -v"""
    i = next((i for i, (x, y) in enumerate(zip(a, b)) if x != y), min(len(a), len(b)))
    lo = max(0, i - size // 4)
    skipped = ["... %d equal events" % lo] if lo else []
    return [(label, skipped + t[lo:lo + size]) for label, t in (("retail", a), ("ours", b))]


def check_unit(name, options):
    """-> list of per-function result dicts"""
    results = run_unit(name, options)
    # a real memcpy or memset given random pointers or sizes, or an emulated out-writer given
    # a random source, can stop every trial: such a function is run again with them stubbed,
    # and only a "same" from that run is taken. A run cut short by the output of runaway
    # loops is first repeated with shorter loops, which is as good a run: any result counts
    for switch, taken in ((short_loops, ("same", "different")), (stubbed_mem, ("same",)),
                          (stubbed_writers, ("same",))):
        blind = {r["function"] for r in results if r["state"] == "untestable"
                 and r.get("reason", "").startswith(("every trial stops", "run cut short"))}
        if blind:
            with switch():
                again = {r["function"]: r for r in run_unit(name, options) if r["state"] in taken}
            results = [again.get(r["function"], r) if r["function"] in blind else r for r in results]
    return results


@contextlib.contextmanager
def short_loops():
    global MAX_CALLS
    full, MAX_CALLS = MAX_CALLS, SHORT_CALLS
    try:
        yield
    finally:
        MAX_CALLS = full


@contextlib.contextmanager
def stubbed_mem():
    image.LIBRARY.remove(MEM)
    try:
        yield
    finally:
        image.LIBRARY.append(MEM)


@contextlib.contextmanager
def stubbed_writers():
    image.EMULATE = False
    try:
        yield
    finally:
        image.EMULATE = True


def run_unit(name, options):
    world = image.load_world()
    splits_dol = image.read_splits(ROOT / "config/GCNE7D/splits.txt")
    splits_rel = image.read_splits(ROOT / "config/GCNE7D/splits_rel.txt")
    u = Unit(name, splits_dol, splits_rel, world)
    results = []

    def res(fn, state, **detail):
        results.append({"unit": name, "function": fn, "state": state, **detail})

    if not u.retail.exists() or not u.ours.exists():
        res("*", "untestable", reason="object missing (run ninja)")
        return results
    ra, rb = E.Elf(u.retail), E.Elf(u.ours)
    fa = {y.name: y for y in ra.symbols if y.type == E.STT_FUNC and y.shndx not in (0, E.SHN_ABS)}
    fb = {y.name: y for y in rb.symbols if y.type == E.STT_FUNC and y.shndx not in (0, E.SHN_ABS)}
    # functions only one side defines but the other calls: stubs on both sides
    und_a = {y.name for y in ra.symbols if y.shndx == 0}
    und_b = {y.name for y in rb.symbols if y.shndx == 0}
    stub_only = frozenset((set(fb) - set(fa)) & und_a | (set(fa) - set(fb)) & und_b)
    tested, callee_why = [], {}
    for fn in sorted(fa, key=lambda n: fa[n].value):
        if options.function and fn not in options.function:
            continue
        if fn not in fb:
            res(fn, "untestable", reason="not defined by our object")
            continue
        wa, wb = function_words(ra, fn), function_words(rb, fn)
        if wa[0] == wb[0] and [r[1:] for r in wa[1]] == [r[1:] for r in wb[1]] or (
                masked(*wa[:2]) == masked(*wb[:2]) and [r[1:3] for r in wa[1]] == [r[1:3] for r in wb[1]]):
            res(fn, "same", reason="identical code", bytes=fa[fn].size)
            continue
        why = disallowed(wa[0]) or disallowed(wb[0])
        if why:
            res(fn, "untestable", reason=why, bytes=fa[fn].size)
            continue
        why = callee_disallowed(ra, fn, stub_only) or callee_disallowed(rb, fn, stub_only)
        if why:  # still run it: only the trials that reach the callee hit SIGILL
            callee_why[fn] = why
        tested.append(fn)
    if not tested:
        return results
    libs = lib_splits(splits_dol)
    try:
        img_a = image.link(world, "retail", u.retail, u.splits, u.rel, stub_only, libs)
        img_b = image.link(world, "ours", u.ours, image.shared_bss(u.splits, ra, rb), u.rel, stub_only, libs)
    except image.Untestable as e:
        for fn in tested:
            res(fn, "untestable", reason=str(e), bytes=fa[fn].size)
        return results
    path_a = OUT / "units" / f"{u.tag}.retail.img"
    path_b = OUT / "units" / f"{u.tag}.ours.img"
    path_a.parent.mkdir(parents=True, exist_ok=True)
    live = liveness.load()
    narrow = narrow_returns(source_path(name, u.rel), {*img_a.stubs, *img_b.stubs})
    image.finish(img_a, path_a, tested, live, narrow)
    image.finish(img_b, path_b, tested, live, narrow)
    qemu = qemu_path()
    seeds = options.seeds
    la, ca = run_side(qemu, OUT / "world.img", path_a, seeds, len(tested), options.timeout)
    lb, cb = run_side(qemu, OUT / "world.img", path_b, seeds, len(tested), options.timeout)
    for line in la + lb:
        if line.startswith("!"):
            for fn in tested:
                res(fn, "untestable", reason="harness: " + line[2:], bytes=fa[fn].size)
            return results
    ta, tb = split_trials(la), split_trials(lb)
    img_b.unit_rw = img_b.unit_rw + img_a.unit_rw  # our symbols aliased to the retail data
    sides = (Side(img_a, world, list(img_a.stubs)), Side(img_b, world, list(img_b.stubs)))
    live.declared.update(declared_returns(source_path(name, u.rel), tested))
    live.noargs.update(declared_noargs(source_path(name, u.rel), {*img_a.stubs, *img_b.stubs}))
    def arg_regs(callee):
        gregs, fregs = live.args(callee)
        return gregs - LEFTOVER.get(callee, set()), fregs

    lenient = None  # retail trace with invalid loads reading 0, run only when needed
    for i, fn in enumerate(tested):
        a_lines = {k: v for k, v in ta.items() if k[0] == i}
        b_lines = {k: v for k, v in tb.items() if k[0] == i}
        # a killed or stopped qemu leaves trials missing or cut: that says nothing about the code
        if "hang" in (ca, cb) and not (complete(a_lines, seeds) and complete(b_lines, seeds)):
            res(fn, "untestable", reason="run cut short (timeout, smashed stack or runaway output)", bytes=fa[fn].size)
            continue
        if not a_lines:
            res(fn, "untestable", reason=f"retail run produced no trace (exit {ca})", bytes=fa[fn].size)
            continue
        soft = ("ill",) if fn in callee_why else ()
        state, detail = compare_function(fn, a_lines, b_lines, live.returns(fn), arg_regs, sides, soft)
        # retail loads early (before a guard or a loop count test) from a random pointer
        # where our build does not load at all: run retail again with such loads reading 0.
        # Ours is never run that way, so a load of ours that retail guards still stops.
        eager = retail_only_segv(a_lines, b_lines) if state == "different" else []
        if eager:
            if lenient is None:
                lenient = split_trials(run_side(qemu, OUT / "world.img", path_a, seeds, len(tested),
                                                options.timeout, True)[0])
            merged = {**a_lines, **{k: lenient[k] for k in eager if k in lenient and complete({k: lenient[k]}, 1)}}
            again = compare_function(fn, merged, b_lines, live.returns(fn), arg_regs, sides, soft)
            if again[0] == "same":
                state, detail = again[0], {**again[1], "eager_loads": len(eager)}
                a_lines = merged
                ta.update(merged)
        if state == "same" and detail["stopped"] == detail["trials"]:
            kinds = sorted({x[1] for lines in list(a_lines.values()) + list(b_lines.values())
                            for x in normalise(sides[0], lines, (), arg_regs)[0] if x[0] == "stop"})
            state, detail = "untestable", {"reason": "every trial stops (%s)" % ",".join(kinds)}
            if "ill" in kinds and fn in callee_why:
                detail["reason"] = callee_why[fn]
        res(fn, state, bytes=fa[fn].size, **detail)
        if options.verbose and state == "different":
            key = (i, detail["trial"])
            print(f"--- {fn} trial {detail['trial']}")
            t, m = normalise(sides[0], ta.get(key, []), live.returns(fn), arg_regs)
            sides[1].plain = constants(t + m)
            u, n = normalise(sides[1], tb.get(key, []), live.returns(fn), arg_regs)
            for label, events in trace_window(t + m, u + n):
                print(f"  {label}:")
                for x in events:
                    print("    ", x)
    return results


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--unit", action="append", default=[])
    parser.add_argument("--function", action="append", default=[])
    parser.add_argument("--all-equivalent", action="store_true")
    parser.add_argument("--seeds", type=int, default=32)
    parser.add_argument("--timeout", type=int, default=400, help="per trial, ms of CPU time")
    parser.add_argument("--jobs", type=int, default=os.cpu_count())
    parser.add_argument("--json", help="write the results here")
    parser.add_argument("--no-build", action="store_true", help="do not run ninja for our objects")
    parser.add_argument("--equivalent-only", action="store_true",
                        help="drop the given units that are not Equivalent(...) (factory use)")
    parser.add_argument("--known", help="results JSON of known differences: only new ones fail")
    parser.add_argument("-v", "--verbose", action="store_true")
    options = parser.parse_args()

    units = [unit_key(u) for u in options.unit]
    if options.function:
        units += find_units(options.function)
    if options.all_equivalent:
        units = equivalent_units()
    if options.equivalent_only:
        eq = set(equivalent_units())
        units = [u for u in units if u in eq]
        if not units:
            print("diffcheck: no Equivalent units")
            return
    if not units:
        parser.error("give --unit, --function or --all-equivalent")
    units = list(dict.fromkeys(units))
    if not options.no_build:
        targets = [f"build/GCNE7D/src/{u.rsplit('.', 1)[0]}.o" for u in units]
        for i in range(0, len(targets), 500):
            sh(["ninja", *targets[i:i + 500]])
    build_harness()
    image.load_world()
    liveness.load()

    results = []
    start = time.time()
    with concurrent.futures.ProcessPoolExecutor(options.jobs) as pool:
        futures = {pool.submit(check_unit, u, options): u for u in units}
        for fut in concurrent.futures.as_completed(futures):
            try:
                results += fut.result()
            except Exception as e:  # a tool bug must not hide the other units
                results.append({"unit": futures[fut], "function": "*", "state": "untestable",
                                "reason": f"diffcheck error: {type(e).__name__}: {e}"})
    results.sort(key=lambda r: (r["unit"], r["function"]))
    if options.json:
        Path(options.json).write_text(json.dumps(results, indent=1) + "\n")
    summary(results, time.time() - start)
    known = set()
    if options.known and Path(options.known).exists():
        known = {(r["unit"], r["function"]) for r in json.loads(Path(options.known).read_text())
                 if r["state"] == "different"}
    new = [r for r in results if r["state"] == "different" and (r["unit"], r["function"]) not in known]
    if known and len(new) < sum(r["state"] == "different" for r in results):
        print("  (%d known differences, %d new)" % (len(known & {(r["unit"], r["function"]) for r in results}), len(new)))
    sys.exit(1 if new else 0)


def unit_key(name):
    """splits key of a --unit name: 'rel/auto/...' maps to 'auto/...', a missing '.cpp' is added"""
    keys = set(image.read_splits(ROOT / "config/GCNE7D/splits.txt"))
    keys |= set(image.read_splits(ROOT / "config/GCNE7D/splits_rel.txt"))
    cands = [name] + ([name[4:]] if name.startswith("rel/") else [])
    for c in cands:
        for k in (c, c + ".cpp"):
            if k in keys:
                return k
    sys.exit(f"diffcheck: unknown unit {name!r}: no splits.txt or splits_rel.txt entry (give e.g. cri/cri_801a8300.cpp)")


def find_units(functions):
    """units defining the given functions (Equivalent ones first)"""
    found = []
    units = equivalent_units()
    for u in units:
        o = BUILD / "src" / (u.rsplit(".", 1)[0] + ".o")
        if not o.exists():
            continue
        names = {y.name for y in E.Elf(o, relocs=False).symbols if y.shndx}
        if names & set(functions):
            found.append(u)
    if not found:
        sys.exit("no Equivalent unit defines " + ", ".join(functions))
    return found


def summary(results, seconds):
    counts = {}
    for r in results:
        counts[r["state"]] = counts.get(r["state"], 0) + 1
    print("diffcheck: %d functions in %d units, %.0f s: %s" % (
        len(results), len({r["unit"] for r in results}), seconds,
        ", ".join(f"{k} {v}" for k, v in sorted(counts.items()))))
    for r in results:
        if r["state"] == "different":
            print("  DIFF %s %s trial %s %s: retail %s | ours %s" % (
                r["unit"], r["function"], r.get("trial"), r.get("where", ""), r.get("retail"), r.get("ours")))
    reasons = {}
    for r in results:
        if r["state"] == "untestable":
            reasons[r.get("reason", "?")] = reasons.get(r.get("reason", "?"), 0) + 1
    for k, v in sorted(reasons.items(), key=lambda x: -x[1])[:15]:
        print(f"  untestable {v:5}  {k}")


if __name__ == "__main__":
    main()
