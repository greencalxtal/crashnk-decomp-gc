"""Memory images for the diffcheck harness.

The world image holds the retail DOL (main.elf) and REL (main_rel.plf) data
at fixed addresses: the DOL at its real addresses, the REL sections from
REL_BASE on. Code of the world is mapped but not executable, so a call through
a pointer into it is caught by the harness and recorded as an indirect call.
Initialised data keeps the retail bytes; .bss gets seeded random words each
trial.

A unit image holds one object (retail or ours), the runtime/MSL objects whose
calls must run for real (_savegpr, __cvt_*, memcpy, math), and one stub per
external function. Our object's data symbols that the world also defines are
redirected to the world copy (our initial bytes are patched over it), so both
sides read and write the same addresses.

Image file: "DCK1", then tagged records (u32 tag, u32 count, payload): MAPS
(addr size prot), BLKS (addr size mode flags [bytes]), STUB (addr hash outmask n, n words to emulate), ICLL (addr outmask), FUNC
(entry), CODE (addr size), PARM (r2 r13 stack heap slots).
"""
import bisect
import os
import pickle
import struct
import zlib
from pathlib import Path

import elf as E

ROOT = Path(__file__).resolve().parents[2]
BUILD = ROOT / "build/GCNE7D"
OUT = ROOT / "build/diffcheck"

REL_BASE = 0x90000000
CODE_BASE = 0x70000000
CODE_LIMIT = 0x70800000
LOCAL_BASE = 0x71000000
SDA_FREE = 0x80299000
SDA_FREE_END = 0x802A7000
HEAP_BASE, HEAP_SIZE = 0x20000000, 0x20000
HEAP_LO, HEAP_SLOTS = 0x20004000, 0x1000
STACK_BASE, STACK_SIZE = 0x30000000, 0x10000
STACK_TOP = STACK_BASE + STACK_SIZE - 0x1000
PAGE = 0x1000

MODE_STATIC, MODE_RANDOM, MODE_ZERO = 0, 1, 2
FLAG_WATCH, FLAG_RESET, FLAG_PATCH = 1, 2, 4

BRANCH_RELOCS = (E.R_PPC_REL24, E.R_PPC_REL14)
EMULATE = True  # run out_writer callees (run.check_unit switches it off to retry)
LIBRARY = [
    "runtime/Runtime/runtime.o",
    "runtime/MSL_C/mem.o",
    "runtime/MSL_C/mem_funcs.o",
    "runtime/MSL_C/string.o",
] + [f"runtime/MSL_C/Math/{n}.o" for n in (
    "e_atan2", "e_fmod", "e_log", "e_log10", "e_pow", "e_rem_pio2", "k_cos", "k_rem_pio2", "k_sin",
    "k_tan", "s_atan", "s_ceil", "s_copysign", "s_cos", "s_floor", "s_frexp", "s_ldexp", "s_modf",
    "s_sin", "s_tan")]


class Untestable(Exception):
    pass


def name_hash(name):
    return zlib.crc32(name.encode()) & 0xFFFFFFFF


def align(v, a):
    return (v + a - 1) & ~(a - 1)


# ---- splits ---------------------------------------------------------------

def read_splits(path):
    units, cur = {}, None
    for line in Path(path).read_text().splitlines():
        if line and not line[0].isspace() and line.rstrip().endswith(":"):
            cur = units.setdefault(line.rstrip()[:-1], {})
            continue
        parts = line.split()
        if cur is not None and len(parts) >= 3 and parts[1].startswith("start:"):
            cur[parts[0]] = (int(parts[1][6:], 16), int(parts[2][4:], 16))
    return units


# ---- world ----------------------------------------------------------------

class World:
    """Retail data image plus the symbol tables used for resolution and tokens."""

    def __init__(self):
        self.names = {}          # unique name -> address
        self.kinds = {}          # name -> "func" | "data"
        self.blocks = []         # (addr, size, mode, flags, bytes)
        self.maps = []           # (addr, size, prot)
        self.text = []           # (lo, hi) non-executable code ranges
        self.ro = []             # (lo, hi) read-only data ranges
        self.rw = []             # (lo, hi) initialised writable data
        self.bss = []            # (lo, hi) zero-initialised data (random in the trials)
        self.small = {}          # section name -> (lo, hi) for .sdata .sbss .sdata2 .sbss2
        self.rel_base = {}       # REL section name -> address
        self.syms = []           # sorted (addr, size, name)
        self.emulated = {}       # name -> words of a function the harness runs itself (out_writer)
        self.mem = {}            # lo -> bytes, for content tokens
        self.r2 = self.r13 = 0

    def read(self, addr, size):
        keys = sorted(self.mem)
        i = bisect.bisect_right(keys, addr) - 1
        if i < 0:
            return b""
        lo = keys[i]
        data = self.mem[lo]
        return data[addr - lo:addr - lo + size]


def out_writer(words):
    """is this a whole function that only copies words or zeroes through r3..r10
    (lwz r0,d(rA); li r0,0; stw r0,d(rA); blr)? The harness runs those instead of a stub."""
    if not words or words[-1] != 0x4E800020:
        return False
    loaded = stored = False
    for w in words[:-1]:
        if w == 0x38000000:
            loaded = True
        elif w & 0xFFE00000 in (0x80000000, 0x90000000) and 3 <= w >> 16 & 31 <= 10:
            if w >> 26 == 32:
                loaded = True
            elif not loaded:
                return False
            else:
                stored = True
        else:
            return False
    return stored


def build_world():
    w = World()
    seen = {}

    def add_symbol(name, addr, size, kind):
        if not name or name[0] in ".$":
            return
        if name in seen and seen[name] != addr:
            seen[name] = None
        else:
            seen[name] = addr
        w.kinds.setdefault(name, kind)
        w.syms.append((addr, size, name))

    def add_emulated(name, data, size):
        if size and not size % 4 and len(data) >= size:
            words = struct.unpack(">%dI" % (size // 4), data[:size])
            if out_writer(words):
                w.emulated[name] = words

    dol = E.Elf(BUILD / "main.elf", relocs=False)
    for s in dol.sections:
        if not s.is_alloc or s.size == 0:
            continue
        lo, hi = s.addr, s.addr + s.size
        if s.is_exec:
            w.text.append((lo, hi))
        elif s.is_bss:
            w.blocks.append((lo, s.size, MODE_RANDOM, FLAG_WATCH, b""))
            w.bss.append((lo, hi))
        elif s.is_write:
            w.blocks.append((lo, s.size, MODE_STATIC, FLAG_WATCH, s.data))
            w.mem[lo] = s.data
            w.rw.append((lo, hi))
        else:
            w.blocks.append((lo, s.size, MODE_STATIC, 0, s.data))
            w.mem[lo] = s.data
        if s.name in (".rodata", ".sdata2", "extab", "extabindex", ".ctors", ".dtors"):
            w.ro.append((lo, hi))
        if s.name in (".sdata", ".sbss", ".sdata2", ".sbss2"):
            w.small[s.name] = (lo, hi)
        w.maps.append((lo, hi))
    for y in dol.symbols:
        if y.shndx in (E.SHN_UNDEF,) or y.type == E.STT_SECTION:
            continue
        if y.name == "_SDA_BASE_":
            w.r13 = y.value
        elif y.name == "_SDA2_BASE_":
            w.r2 = y.value
        if y.shndx == E.SHN_ABS:
            if y.name.startswith("_"):  # linker symbols (_db_stack_addr): a name, no bytes
                seen[y.name] = y.value
            continue
        sec = dol.sections[y.shndx]
        add_symbol(y.name, y.value, y.size, "func" if sec.is_exec else "data")
        if sec.is_exec:
            add_emulated(y.name, sec.data[y.value - sec.addr:], y.size)

    # not the preplf: it keeps unused constants the final link strips, so its addresses are not the split's
    rel = E.Elf(BUILD / "main_rel/main_rel.plf", reloc_sections={".data", ".rodata", ".ctors", ".dtors"})
    base = REL_BASE
    for s in rel.sections:
        if s.is_alloc and s.size:
            w.rel_base[s.name] = base
            s.addr = base
            base = align(base + s.size, 0x10000)
    rel_syms = {}
    for y in rel.symbols:
        if y.type == E.STT_SECTION or y.shndx in (E.SHN_UNDEF, E.SHN_ABS) or y.shndx >= len(rel.sections):
            continue
        sec = rel.sections[y.shndx]
        if not sec.is_alloc:
            continue
        add_symbol(y.name, sec.addr + y.value, y.size, "func" if sec.is_exec else "data")
        rel_syms[y.index] = sec.addr + y.value
        if sec.is_exec:
            add_emulated(y.name, sec.data[y.value:], y.size)
    for s in rel.sections:
        if not s.is_alloc or not s.size:
            continue
        lo, hi = s.addr, s.addr + s.size
        w.maps.append((lo, hi))
        if s.is_exec:
            w.text.append((lo, hi))
            continue
        if s.is_bss:
            w.blocks.append((lo, s.size, MODE_RANDOM, FLAG_WATCH, b""))
            w.bss.append((lo, hi))
            continue
        data = bytearray(s.data)
        for r in s.relocs:
            y = rel.symbols[r.sym]
            if r.sym in rel_syms:
                value = rel_syms[r.sym]
            elif y.type == E.STT_SECTION:
                value = rel.sections[y.shndx].addr
            else:
                value = seen.get(y.name) or 0
            if r.type == E.R_PPC_ADDR32:
                struct.pack_into(">I", data, r.offset, (value + r.addend) & 0xFFFFFFFF)
        data = bytes(data)
        w.mem[lo] = data
        if s.is_write:
            w.blocks.append((lo, s.size, MODE_STATIC, FLAG_WATCH, data))
            w.rw.append((lo, hi))
        else:
            w.blocks.append((lo, s.size, MODE_STATIC, 0, data))
            w.ro.append((lo, hi))
    w.names = {k: v for k, v in seen.items() if v is not None}
    w.syms.sort()
    # page-aligned union of every range
    spans = sorted((lo & ~(PAGE - 1), align(hi, PAGE)) for lo, hi in w.maps)
    merged = []
    for lo, hi in spans:
        if merged and lo <= merged[-1][1]:
            merged[-1][1] = max(merged[-1][1], hi)
        else:
            merged.append([lo, hi])
    w.maps = [(lo, hi - lo, 3) for lo, hi in merged]
    assert merged[-1][1] <= REL_BASE + 0x01000000
    return w


def load_world():
    """World, cached in build/diffcheck (rebuilt when the inputs change)."""
    OUT.mkdir(parents=True, exist_ok=True)
    inputs = [BUILD / "main.elf", BUILD / "main_rel/main_rel.plf", Path(__file__)]
    stamp = max(p.stat().st_mtime for p in inputs)
    cache = OUT / "world.pkl"
    if cache.exists() and cache.stat().st_mtime > stamp and (OUT / "world.img").exists():
        with open(cache, "rb") as f:
            return pickle.load(f)
    w = build_world()
    write_image(OUT / "world.img", maps=w.maps, blocks=w.blocks)
    tmp = cache.with_suffix(".tmp%d" % os.getpid())
    with open(tmp, "wb") as f:
        pickle.dump(w, f)
    tmp.replace(cache)
    return w


def write_image(path, maps=(), blocks=(), stubs=(), funcs=(), code=(), params=None, aliases=(), icalls=()):
    out = [b"DCK1"]

    def rec(tag, items):
        out.append(tag + struct.pack(">I", len(items)))

    rec(b"MAPS", maps)
    for m in maps:
        out.append(struct.pack(">III", *m))
    rec(b"BLKS", blocks)
    for addr, size, mode, flags, data in blocks:
        out.append(struct.pack(">IIII", addr, size, mode, flags))
        if mode == MODE_STATIC:
            out.append(bytes(data).ljust(align(size, 4), b"\0"))
    rec(b"STUB", stubs)
    for addr, key, mask, *words in stubs:
        words = words[0] if words else ()
        out.append(struct.pack(">%dI" % (4 + len(words)), addr, key, mask, len(words), *words))
    rec(b"ICLL", icalls)
    for entry in icalls:
        out.append(struct.pack(">II", *entry))
    rec(b"FUNC", funcs)
    for entry in funcs:
        out.append(struct.pack(">I", entry))
    rec(b"CODE", code)
    for lo, size in code:
        out.append(struct.pack(">II", lo, size))
    rec(b"ALIA", aliases)
    for true, size, addr in aliases:
        out.append(struct.pack(">III", true, size, addr))
    if params:
        rec(b"PARM", params)
        out.append(struct.pack(">%dI" % len(params), *params))
    tmp = Path(str(path) + ".tmp%d" % os.getpid())
    tmp.write_bytes(b"".join(out))
    tmp.replace(path)


# ---- unit linker ----------------------------------------------------------

class Obj:
    """One object placed in a unit image."""

    def __init__(self, path, kind, splits=None):
        self.path = Path(path)
        self.kind = kind            # "test", "lib"
        self.elf = E.Elf(path)
        self.splits = splits or {}  # section name -> true start (retail objects)
        self.addr = {}              # section index -> address


class Image:
    def __init__(self, world, side):
        self.world = world
        self.side = side                 # "retail" | "ours"
        self.blocks = []
        self.maps = []
        self.code_end = CODE_BASE
        self.local_end = LOCAL_BASE
        self.sda_end = SDA_FREE
        self.stubs = {}                  # name -> address
        self.syms = []                   # (addr, size, name, kind) placed by this image
        self.local_ro = []               # (lo, hi, bytes)
        self.local_rw = []               # (lo, hi)
        self.unit_rw = []                # (lo, hi, initial bytes or None for bss) of the tested object
        self.functions = {}              # tested name -> address
        self.aliases = []                # (true address, size, loaded address) of loaded functions
        self.unresolved = set()

    # placement helpers
    def place_code(self, size, a=16):
        addr = align(self.code_end, a)
        self.code_end = addr + size
        if self.code_end > CODE_LIMIT:
            raise Untestable("code area overflow")
        return addr

    def place_local(self, sec):
        a = max(sec.align, 4)
        if sec.name in (".sdata", ".sbss", ".sdata2", ".sbss2"):
            addr = align(self.sda_end, a)
            self.sda_end = addr + sec.size
            if self.sda_end > SDA_FREE_END:
                raise Untestable("small data area overflow")
        else:
            addr = align(self.local_end, a)
            self.local_end = addr + sec.size
        return addr


def alias_size(size, retail_size):
    """Alias range length for a loaded copy: our size, clamped to the retail size
    so a larger copy never covers the next retail function (the harness takes the
    first matching alias, which would send its calls into our copy's tail)."""
    return min(size, retail_size) if retail_size else size


def shared_bss(splits, retail, ours):
    """Split starts our .bss/.sbss can take: only where ours fits in retail's section,
    so that it never covers a neighbour's data.
    shortcut: offsets are assumed to follow retail's order; map per symbol if a unit's does not."""
    out = {}
    for name in (".bss", ".sbss"):
        a, b = retail.section(name), ours.section(name)
        if name in splits and a and b and b.size <= a.size:
            out[name] = splits[name]
    return out


def interior_from_data(r, sec):
    return not sec.is_exec and r.addend != 0


def is_retail_writable_data(name):
    return name in (".data", ".bss", ".sdata", ".sbss")


def link(world, side, test_obj, splits_for_test, rel_unit, stub_only=frozenset(), lib_splits=None):
    """Build the unit image for one side. Returns the Image (with .write())."""
    img = Image(world, side)
    objs = [Obj(test_obj, "test", splits_for_test)]
    for rel in LIBRARY:
        path = BUILD / "obj" / rel
        if path.exists():
            key = rel[:-2]
            objs.append(Obj(path, "lib", (lib_splits or {}).get(key, {})))

    # global definitions across the loaded objects
    defs = {}
    for o in objs:
        for y in o.elf.symbols:
            if y.bind in (E.STB_GLOBAL, E.STB_WEAK) and y.shndx not in (E.SHN_UNDEF, E.SHN_ABS, E.SHN_COMMON):
                if y.name in stub_only and o.kind == "test":
                    continue
                if y.name not in defs or (defs[y.name][0].kind == "lib" and o.kind == "test"):
                    defs[y.name] = (o, y)

    # place sections
    for o in objs:
        retail_like = o.kind == "lib" or side == "retail"
        for s in o.elf.sections:
            if not s.is_alloc or s.size == 0:
                continue
            if s.is_exec:
                o.addr[s.index] = img.place_code(s.size, max(s.align, 4))
                continue
            # our statics have names retail does not: share retail's .bss/.sbss by offset
            if retail_like or (s.is_bss and s.name in o.splits):
                start = o.splits.get(s.name)
                if start is None:
                    raise Untestable(f"{o.path.name}: no split address for {s.name}")
                o.addr[s.index] = start
                continue
            o.addr[s.index] = img.place_local(s)

    def true_text(name):
        a = world.names.get(name)
        return a if a is not None and world.kinds.get(name) == "func" else None

    def resolve(o, r, sec):
        """address of the relocation target, or raise"""
        y = o.elf.symbols[r.sym]
        branch = r.type in BRANCH_RELOCS
        local = y.bind == E.STB_LOCAL and y.shndx not in (E.SHN_UNDEF,)
        if y.type == E.STT_SECTION:
            return o.addr[y.shndx]
        owner = None
        if local:
            owner = (o, y)
        elif y.name in defs and not (y.name in stub_only):
            owner = defs[y.name]
        if y.shndx == E.SHN_ABS:
            return y.value
        if owner is not None:
            oo, yy = owner
            ts = oo.elf.sections[yy.shndx]
            if ts.is_exec:
                # a jump-table entry (data -> function + offset) goes straight to the
                # loaded copy: past the retail size no alias would cover the offset
                if not branch and not interior_from_data(r, sec) and true_text(yy.name) is not None:
                    return true_text(yy.name)
                return oo.addr[yy.shndx] + yy.value
            # data
            if oo.kind == "test" and side == "ours" and yy.name in world.names and not yy.name.startswith("@"):
                return world.names[yy.name]
            return oo.addr[yy.shndx] + yy.value
        # external
        if branch or (y.name in stub_only):
            if branch:
                return stub(y.name)
        a = world.names.get(y.name)
        if a is not None:
            return a
        if not branch and y.type == E.STT_FUNC:
            return stub(y.name)
        img.unresolved.add(y.name)
        raise Untestable(f"unresolved symbol {y.name}")

    stub_list = []

    def stub(name):
        if name not in img.stubs:
            img.stubs[name] = None
            stub_list.append(name)
        return ("stub", name)

    # first pass: collect stubs (addresses assigned after the code)
    relocated = []
    for o in objs:
        for s in o.elf.sections:
            if s.index not in o.addr:
                continue
            retail_like = o.kind == "lib" or side == "retail"
            if not s.is_exec and (retail_like or (s.is_bss and s.name in o.splits)):
                if o.kind == "test" and (s.is_write or s.is_bss):
                    lo = o.addr[s.index]
                    img.unit_rw.append((lo, lo + s.size, None if s.is_bss else world.read(lo, s.size)))
                continue  # the world holds these bytes
            targets = []
            for r in s.relocs:
                targets.append(resolve(o, r, s))
            relocated.append((o, s, targets))
    stub_base = align(img.code_end, 32)
    for i, name in enumerate(stub_list):
        img.stubs[name] = stub_base + 32 * i
    img.code_end = stub_base + 32 * len(stub_list)
    if img.code_end > CODE_LIMIT:
        raise Untestable("code area overflow")

    # second pass: apply relocations, emit blocks
    for o, s, targets in relocated:
        base = o.addr[s.index]
        data = bytearray(s.data) if not s.is_bss else bytearray(s.size)
        for r, t in zip(s.relocs, targets):
            if isinstance(t, tuple):
                t = img.stubs[t[1]]
            apply(img, data, base, r, t, s)
        data = bytes(data)
        if s.is_exec:
            img.blocks.append((base, s.size, MODE_STATIC, 0, data))
        elif s.is_bss:
            img.blocks.append((base, s.size, MODE_ZERO, FLAG_WATCH, b""))
            img.local_rw.append((base, base + s.size))
            img.unit_rw.append((base, base + s.size, None))
        elif s.is_write:
            img.blocks.append((base, s.size, MODE_STATIC, FLAG_WATCH, data))
            img.local_rw.append((base, base + s.size))
            img.unit_rw.append((base, base + s.size, data))  # relocated: pointer tables
        else:
            img.blocks.append((base, s.size, MODE_STATIC, 0, data))
            img.local_ro.append((base, base + s.size, data))
        # our initialised symbols that alias world data: patch our bytes over the world copy
        if o.kind == "test" and side == "ours" and not s.is_exec and not s.is_bss:
            for y in o.elf.symbols:
                if y.shndx != s.index or y.type == E.STT_SECTION or not y.size:
                    continue
                if y.name in world.names and not y.name.startswith("@"):
                    img.blocks.append((world.names[y.name], y.size, MODE_STATIC, FLAG_PATCH,
                                       data[y.value:y.value + y.size]))

    # symbols for tokens and the tested functions
    retail_sizes = {a: sz for a, sz, _ in world.syms}
    alias_seen = set()
    for o in objs:
        for y in o.elf.symbols:
            if y.shndx in (E.SHN_UNDEF, E.SHN_ABS, E.SHN_COMMON) or y.type == E.STT_SECTION:
                continue
            if y.shndx not in o.addr or not y.name:
                continue
            s = o.elf.sections[y.shndx]
            addr = o.addr[y.shndx] + y.value
            img.syms.append((addr, y.size, y.name, "func" if s.is_exec else "data"))
            if o.kind == "test" and s.is_exec and y.type == E.STT_FUNC:
                img.functions[y.name] = addr
            if (s.is_exec and y.size and true_text(y.name) is not None
                    and (y.bind == E.STB_LOCAL or defs.get(y.name, (None, None))[1] is y)):
                t = true_text(y.name)
                if t not in alias_seen:  # the harness takes the first match anyway
                    alias_seen.add(t)
                    img.aliases.append((t, alias_size(y.size, retail_sizes.get(t)), addr))
    for name, addr in img.stubs.items():
        img.syms.append((addr, 32, name, "func"))
    img.syms.sort()
    return img


def apply(img, data, base, r, value, sec):
    v = (value + r.addend) & 0xFFFFFFFF
    p = base + r.offset
    o = r.offset
    t = r.type
    if t == E.R_PPC_EMB_SDA21:  # mwcc points at the immediate (insn+2), dtk at the instruction
        o &= ~3
        p = base + o
    if t == E.R_PPC_ADDR32:
        struct.pack_into(">I", data, o, v)
    elif t == E.R_PPC_REL32:
        struct.pack_into(">I", data, o, (v - p) & 0xFFFFFFFF)
    elif t in (E.R_PPC_ADDR16_LO, E.R_PPC_ADDR16):
        struct.pack_into(">H", data, o, v & 0xFFFF)
    elif t == E.R_PPC_ADDR16_HI:
        struct.pack_into(">H", data, o, v >> 16)
    elif t == E.R_PPC_ADDR16_HA:
        struct.pack_into(">H", data, o, ((v + 0x8000) >> 16) & 0xFFFF)
    elif t == E.R_PPC_REL24:
        d = (v - p) & 0xFFFFFFFF
        if not (d < 0x02000000 or d >= 0xFE000000):
            raise Untestable(f"branch out of range to {v:#x}")
        insn = struct.unpack_from(">I", data, o)[0]
        struct.pack_into(">I", data, o, (insn & ~0x03FFFFFC & 0xFFFFFFFF) | (d & 0x03FFFFFC))
    elif t == E.R_PPC_REL14:
        d = (v - p) & 0xFFFFFFFF
        insn = struct.unpack_from(">I", data, o)[0]
        struct.pack_into(">I", data, o, (insn & ~0xFFFC & 0xFFFFFFFF) | (d & 0xFFFC))
    elif t == E.R_PPC_EMB_SDA21:
        w = img.world
        reg = None
        for name, (lo, hi) in w.small.items():
            if lo <= v < hi:
                reg = 2 if name in (".sdata2", ".sbss2") else 13
        if reg is None and SDA_FREE <= v < SDA_FREE_END:
            reg = 13 if v - w.r13 < 0x8000 else 2
        if reg is None:
            raise Untestable(f"SDA21 target {v:#x} outside the small data areas")
        d = v - (w.r2 if reg == 2 else w.r13)
        if not -0x8000 <= d < 0x8000:
            raise Untestable(f"SDA21 target {v:#x} out of range")
        insn = struct.unpack_from(">I", data, o)[0]
        insn = (insn & 0xFFE00000) | (reg << 16) | (d & 0xFFFF)
        struct.pack_into(">I", data, o, insn)
    else:
        raise Untestable(f"relocation type {t}")


def finish(img, path, tested, live, narrow=None):
    """Write the unit image; tested: function names in harness order,
    live: liveness.Liveness (which arguments of a stub may be out-pointers),
    narrow: stub name -> return width code of the harness (see run.narrow_returns)."""
    maps = []
    spans = [(CODE_BASE, img.code_end, 7), (HEAP_BASE, HEAP_BASE + HEAP_SIZE, 3),
             (STACK_BASE, STACK_BASE + STACK_SIZE, 3)]
    if img.local_end > LOCAL_BASE:
        spans.append((LOCAL_BASE, img.local_end, 3))
    if img.sda_end > SDA_FREE:
        spans.append((SDA_FREE, img.sda_end, 3))
    for lo, hi, prot in spans:
        lo = lo & ~(PAGE - 1)
        maps.append((lo, align(hi, PAGE) - lo, prot))
    blocks = list(img.blocks)
    blocks.append((HEAP_BASE, HEAP_SIZE, MODE_RANDOM, FLAG_WATCH, b""))
    blocks.append((STACK_BASE, STACK_SIZE, MODE_ZERO, FLAG_RESET, b""))
    stubs = [(addr, name_hash(name), live.out_mask(name) | (narrow or {}).get(name, 0) << 8,
              img.world.emulated.get(name, ()) if EMULATE else ())
             for name, addr in img.stubs.items()]
    funcs = [img.functions[n] for n in tested]
    # sorted like world.syms; functions not listed get all of r3..r10
    icalls = [(s[0], m) for s in img.world.syms if (m := live.out_mask(s[2])) != 0xFF]
    code = [(CODE_BASE, img.code_end - CODE_BASE)]
    params = (img.world.r2, img.world.r13, STACK_TOP, HEAP_LO, HEAP_SLOTS)
    write_image(path, maps=maps, blocks=blocks, stubs=stubs, funcs=funcs, code=code, params=params,
                aliases=img.aliases, icalls=icalls)
