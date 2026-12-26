#!/usr/bin/env python3
"""Generate the port's game-data objects from the user's own main.dol / main.rel.

    python3 port/tools/gen_data.py --out build/port/gen/data.c \\
        --provided build/port/gen/data_provided.txt \\
        --report build/port/gen/data.txt \\
        --objects-file build/port/objects.txt \\
        --dol orig/GCNE7D/sys/main.dol --rel orig/GCNE7D/sys/main.rel \\
        --symbols config/GCNE7D/symbols.txt --symbols-rel config/GCNE7D/symbols_rel.txt \\
        --splits-rel config/GCNE7D/splits_rel.txt

What it does
  1. reads the object files the port links and finds the data symbols they
     reference but nobody defines (the same set gen_stubs.py would stub);
  2. looks each one up in config/GCNE7D/symbols*.txt (REL names that are not
     listed there carry their section and offset in the name, lbl_1_data_548);
  3. copies its bytes out of the user's main.dol / main.rel (DOL: address from
     the DOL header; REL: section-relative address plus the REL section table);
  4. writes them as C definitions into the gitignored build directory, with
     big-endian scalars converted to host order and 32-bit pointer words
     replaced by expressions that name the target symbol, so the host linker
     assigns the real port address (a raw GameCube address would be wrong).

No game byte is ever written into the repository: the output lives under the
port's build directory, and the tool runs only when the user's image exists.
Without main.dol/main.rel it writes an empty data.c and the port falls back to
the guarded data stubs of gen_stubs.py.

Symbols whose section is .bss/.sbss/.sbss2 are left to gen_stubs.py: zero is
the real content and needs no game bytes.
"""
import argparse
import bisect
import re
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import gen_stubs  # noqa: E402  (same directory; shared undefined-symbol scan)

DECOMP_LIKE = gen_stubs.DECOMP_LIKE
HOST_LIKE = gen_stubs.HOST_LIKE
nm = gen_stubs.nm
call_targets = gen_stubs.call_targets
host_exports = gen_stubs.host_exports

SYM_LINE = re.compile(r"^(\S+)\s*=\s*([.\w]+):(0x[0-9A-Fa-f]+|[0-9A-Fa-f]+);\s*//\s*(.*)$")
REL_NAME = re.compile(r"^lbl_1_([a-z0-9]+)_([0-9A-Fa-f]+)$")
SECTION_ALIASES = {
    "text": ".text", "ctors": ".ctors", "dtors": ".dtors", "rodata": ".rodata",
    "data": ".data", "bss": ".bss", "sdata": ".sdata", "sbss": ".sbss",
    "sdata2": ".sdata2", "sbss2": ".sbss2",
}
BSS_SECTIONS = (".bss", ".sbss", ".sbss2")
FILE_SECTIONS = (".ctors", ".dtors", ".rodata", ".data", ".sdata", ".sdata2",
                 "extab", "extabindex")


# --- the retail images ---------------------------------------------------------

class DolImage:
    """The boot DOL: a header with 7 text and 11 data segments, then bss."""

    def __init__(self, path):
        self.path = path
        self.blob = Path(path).read_bytes()
        h = self.blob
        text_off = struct.unpack(">7I", h[0x00:0x1C])
        data_off = struct.unpack(">11I", h[0x1C:0x48])
        text_addr = struct.unpack(">7I", h[0x48:0x64])
        data_addr = struct.unpack(">11I", h[0x64:0x90])
        text_size = struct.unpack(">7I", h[0x90:0xAC])
        data_size = struct.unpack(">11I", h[0xAC:0xD8])
        self.bss_addr, self.bss_size = struct.unpack(">2I", h[0xD8:0xE0])
        self.segments = []  # (addr, size, file offset)
        for i in range(7):
            if text_size[i]:
                self.segments.append((text_addr[i], text_size[i], text_off[i]))
        for i in range(11):
            if data_size[i]:
                self.segments.append((data_addr[i], data_size[i], data_off[i]))
        self.segments.sort()

    def locate(self, addr):
        """(file offset) for a loaded address, None for bss, -1 for unmapped."""
        for a, size, off in self.segments:
            if a <= addr < a + size:
                return off + (addr - a)
        if self.bss_addr <= addr < self.bss_addr + self.bss_size:
            return None
        return -1

    def region(self, sym):
        """(base, size, file offset) of the section around a symbol; None for
        bss, -1 for unmapped."""
        for seg in self.segments:
            if seg[0] <= sym.addr < seg[0] + seg[1]:
                return seg
        return self.locate(sym.addr)

    def mapped(self, addr):
        return self.locate(addr) != -1


class RelImage:
    """The game REL: sections by index; names come from splits_rel.txt order."""

    def __init__(self, path, splits_rel):
        self.path = path
        self.blob = Path(path).read_bytes()
        h = self.blob
        self.num_sections, info_off = struct.unpack(">2I", h[0x0C:0x14])
        entries = []
        for i in range(self.num_sections):
            off, size = struct.unpack(">2I", h[info_off + 8 * i:info_off + 8 * i + 8])
            entries.append((off, size))
        # Section names in file order from the Sections block of splits_rel.txt;
        # the first entries of the retail table are empty, so assign the names
        # to the non-empty entries in order.
        names = []
        in_sections = False
        for line in Path(splits_rel).read_text().splitlines():
            if line.startswith("Sections:"):
                in_sections = True
                continue
            if in_sections:
                m = re.match(r"\s+(\.\w+)\s+type:(\w+)", line)
                if not m:
                    break
                names.append((m.group(1), m.group(2)))
        self.sections = {}   # name -> (file offset, size, is_bss)
        index = {}           # section number -> name
        it = iter(entries[3:])  # sections 0-2 are empty in the retail REL
        for name, typ in names:
            try:
                off, size = next(it)
            except StopIteration:
                break
            is_bss = typ == "bss"
            self.sections[name] = (off, size, is_bss)
            index[len(index) + 3] = name
        # name -> {offset: (module, target section, addend)} of the ADDR32 words
        self.pointers = {}
        imp_off, imp_size = struct.unpack(">2I", h[0x28:0x30])
        for module, pos in struct.iter_unpack(">2I", h[imp_off:imp_off + imp_size]):
            words, at = {}, 0
            while True:
                delta, typ, section, addend = struct.unpack(">HBBI", h[pos:pos + 8])
                pos += 8
                if typ == 203:      # R_DOLPHIN_END
                    break
                if typ == 202:      # R_DOLPHIN_SECTION
                    words, at = self.pointers.setdefault(index[section], {}), 0
                    continue
                at += delta
                if typ == 1:        # R_PPC_ADDR32
                    words[at] = (module, index.get(section), addend)

    def locate(self, section, addr):
        """File offset of a section-relative address, None for bss."""
        sec = self.sections.get(section)
        if not sec:
            return -1
        off, size, is_bss = sec
        if addr < 0 or addr >= size:
            return -1
        return None if is_bss else off + addr

    def region(self, sym):
        off = self.locate(sym.section, sym.addr)
        if off is None or off == -1:
            return off
        return 0, self.sections[sym.section][1], self.sections[sym.section][0]


# --- symbols ------------------------------------------------------------------

# Byte and halfword tables that symbols.txt lists without a data: type. As words
# they would come out with their elements shuffled on a little-endian host. They
# are the untyped symbols that retail code indexes with lbzx/lhzx or reads as such.
NARROW = {name: width for width, names in {
    1: """__ctype_map __lower_map __upper_map DSPInitCode
          GXTexMode0Ids GXTexMode1Ids GXTexImage0Ids GXTexImage1Ids
          GXTexImage2Ids GXTexImage3Ids GXTexTlutIds
          lbl_802974A8 lbl_802974AC lbl_802974B0 lbl_802974F0
          lbl_801E7510 lbl_801E7518 lbl_801E7520 lbl_801E752C
          lbl_80209B18 lbl_80210EE0 lbl_80222C28""",
    2: "__MIXVolumeTable lbl_8022B2A8 lbl_8022D210 lbl_8022D830",
}.items() for name in names.split()}

# zlib's fixed Huffman tables in lbl_1_data_1B5D0: {u8 exop, bits; u32 base} from +0xD0 to its end.
HUFT_WORDS = range(0xD0 // 4, 0x11D0 // 4, 2)

# The same for the REL, whose symbols have no size: leading words that are bytes.
# The one-word ones are the strings of 1 to 3 characters that string_words does
# not dare to guess ("/" is also 0x2F000000); dtk's analysis lists them as .string.
BYTE_WORDS = {"lbl_1_data_C40": 0xB0 // 4, "lbl_1_rodata_178": 2, "lbl_1_rodata_180": 2,
              "lbl_1_rodata_16EE8": 0x100 // 4} | dict.fromkeys("""
    lbl_1_data_129C0 lbl_1_data_13F6C lbl_1_data_144F8 lbl_1_data_14810 lbl_1_data_15E68
    lbl_1_data_1AF94 lbl_1_data_1AF98 lbl_1_data_1AF9C lbl_1_data_1B124 lbl_1_data_1B140
    lbl_1_data_1B28C lbl_1_data_1B50 lbl_1_data_1B54 lbl_1_data_1C20 lbl_1_data_1D218
    lbl_1_data_26524 lbl_1_data_26F74 lbl_1_data_26F78 lbl_1_data_26F7C lbl_1_data_29B40
    lbl_1_data_29BB4 lbl_1_data_2F38 lbl_1_data_2F484 lbl_1_data_2F94 lbl_1_data_2F98
    lbl_1_data_2F9C lbl_1_data_2FA0 lbl_1_data_30 lbl_1_data_34298 lbl_1_data_3C78
    lbl_1_rodata_18354 lbl_1_rodata_18518 lbl_1_rodata_1851C lbl_1_rodata_18520
    lbl_1_rodata_1852C lbl_1_rodata_18DC0 lbl_1_rodata_19A08 lbl_1_rodata_19BD8
    lbl_1_rodata_19BDC lbl_1_rodata_19BF0 lbl_1_rodata_1C5C8 lbl_1_rodata_1CAA8
    lbl_1_rodata_1CF90 lbl_1_rodata_1D540 lbl_1_rodata_1D54C lbl_1_rodata_1EEDC
    lbl_1_rodata_1F048 lbl_1_rodata_1F48C lbl_1_rodata_1F490 lbl_1_rodata_1F5B0
    lbl_1_rodata_1F5C0 lbl_1_rodata_1F95C lbl_1_rodata_1FA24 lbl_1_rodata_20068
    lbl_1_rodata_20094 lbl_1_rodata_200B8 lbl_1_rodata_200D8 lbl_1_rodata_20668
    lbl_1_rodata_217BC lbl_1_rodata_21818 lbl_1_rodata_23C04 lbl_1_rodata_24344
    lbl_1_rodata_24348 lbl_1_rodata_246C0
    lbl_1_data_2808C lbl_1_data_2EAD8 lbl_1_data_2EEC0 lbl_1_data_36578 lbl_1_data_AB50
""".split(), 1)

# Words inside a REL symbol that retail reads with lbz or lhz: {offset: width}.
SUBWORDS = {"lbl_1_data_1E2B0": {0: 2}, "lbl_1_data_27A60": {0xBC: 1}, "lbl_1_data_27FC8": {0xC4: 1},
            "lbl_1_data_3FE8": {0xC8: 1}, "lbl_1_data_9210": {0x53C: 1, 0x540: 1}, "lbl_1_data_A9E8": {0xC0: 1, 0xC8: 1}}

class Sym:
    __slots__ = ("name", "module", "section", "addr", "size", "attrs", "listed")

    def __init__(self, name, module, section, addr, size, attrs, listed):
        self.name, self.module, self.section = name, module, section
        self.addr, self.size, self.attrs, self.listed = addr, size, attrs, listed

    def data_width(self):
        if self.name in NARROW:
            return NARROW[self.name]
        m = re.search(r"data:(\w+)", self.attrs)
        t = m.group(1) if m else ""
        if t == "string":
            return 1
        if t in ("byte", "1byte"):
            return 1
        if t == "2byte":
            return 2
        if t in ("4byte", "float"):
            return 4
        if t in ("8byte", "double"):
            return 8
        if self.size and self.size % 4:
            return 1
        return 4

    def is_bss(self):
        return self.section in BSS_SECTIONS


def load_symbols(path, module, table):
    for line in Path(path).read_text().splitlines():
        m = SYM_LINE.match(line)
        if not m:
            continue
        name, section, addr, attrs = m.groups()
        sm = re.search(r"size:(0x[0-9A-Fa-f]+|\d+)", attrs)
        size = int(sm.group(1), 0) if sm else 0
        sec = section.split(":")[0]
        # first definition wins (symbols_rel.txt may repeat dtk names)
        table.setdefault(name, Sym(name, module, sec, int(addr, 16), size, attrs, True))


def infer_rel_symbol(name, table):
    """A REL data name that symbols_rel.txt does not list: lbl_1_data_548."""
    m = REL_NAME.match(name)
    if not m:
        return None
    section = SECTION_ALIASES.get(m.group(1))
    if not section:
        return None
    s = Sym(name, "rel", section, int(m.group(2), 16), 0, "", False)
    table[name] = s
    return s


# --- code generation ------------------------------------------------------------

IGB_MAGIC = bytes.fromhex("dafa0000")

# DOL tables of structs that mix field sizes: (first address, end, struct format)
STRUCTS = [
    (0x801EB8E0, 0x801EB9A0, "16H160B"),    # CRI video: clip words, then scan and quantiser tables
    (0x80208370, 0x80208500, "3I4BI"),      # igImage formats: TblRec[]
    (0x80209FE0, 0x80209FE8, "4B"),         # two GXColor constants
    (0x80212A58, 0x80212CD4, "3I4BI" * 31 + "4I"),  # TexFormatInfo[31], then four words
    (0x802231F8, 0x802242F8, "4BI"),        # zlib's fixed Huffman tables: {u8 exop, bits; u32 base}
    (0x8022C244, 0x8022C314, "3I4B"),       # GXDefaultVATList: GXVtxAttrFmtList[]
    (0x8022C490, 0x8022C9B8, "I7H2xI36B"),  # the SDK's GXRenderModeObj tables
]


def swap_structs(raw, fmt):
    """The bytes of an array of big-endian structs in host order."""
    fields = [f for one in struct.iter_unpack(">" + fmt, raw) for f in one]
    return struct.pack("=" + fmt * (len(raw) // struct.calcsize(">" + fmt)), *fields)


class DataWriter:
    def __init__(self, pointer_size=4):
        self.pointer_size = pointer_size
        self.lines = []
        self.targets = {}   # asm symbol -> C identifier
        self.n_target = 0
        self.stats = {"symbols": 0, "bytes": 0, "ptr_words": 0, "ptr_unmapped": 0}

    def target(self, name):
        if name not in self.targets:
            cid = f"gc_tgt_{self.n_target}"
            self.n_target += 1
            self.targets[name] = cid
        return self.targets[name]

    def pointer_expr(self, name, delta):
        if self.pointer_size != 4:
            return None  # a 64-bit host cannot hold a GameCube pointer in a data word
        cid = self.target(name)
        return f"((uint32_t)(uintptr_t)({cid}" + (f" + 0x{delta:X}" if delta else "") + "))"

    def member(self, sym, raw, resolver):
        """(C type, count, values) of one symbol's bytes."""
        width = sym.data_width()
        n = len(raw)
        for first, end, fmt in STRUCTS:
            if sym.module == "dol" and first <= sym.addr < end:
                return "uint8_t", n, [f"0x{b:02X}" for b in swap_structs(raw, fmt)]
        # an .igb file linked into the REL (the fonts, lbl_1_rodata_1B8) is little-endian already
        if width == 1 or n % width or raw[0x28:0x2C] == IGB_MAGIC:
            return "uint8_t", n, [f"0x{b:02X}" for b in raw]
        text = string_words(raw) if width == 4 else set()
        text.update(range(BYTE_WORDS.get(sym.name, 0)))
        if sym.name == "lbl_1_data_1B5D0" and n >= 0x11D0:
            text.update(HUFT_WORDS)
        vals = []
        for i in range(n // width):
            chunk = raw[i * width:(i + 1) * width]
            if i in text:   # characters keep their byte order on the host
                vals.append(f"0x{int.from_bytes(chunk, sys.byteorder):08X}")
                continue
            v = int.from_bytes(chunk, "big")
            tgt = resolver(v) if width == 4 and sym.section != ".sdata2" else None
            expr = self.pointer_expr(*tgt) if tgt is not None else None
            if expr is not None:
                self.stats["ptr_words"] += 1
            vals.append(expr or f"0x{v:0{width * 2}X}")
        return {2: "uint16_t", 4: "uint32_t", 8: "uint64_t"}[width], n // width, vals

    def emit_region(self, cid, base, blob, syms, resolver, pointers=None):
        """One section as a single object: mwcc code addresses a unit's data as
        base symbol + offset, so neighbours must keep their retail distance.
        `pointers` holds the relocated words of a REL section by offset."""
        pointers = pointers or {}
        narrow = {s.addr - base + o: w for s in syms for o, w in SUBWORDS.get(s.name, {}).items()}
        cuts = sorted({**pointers, **narrow})
        fields, inits = [], []

        def add(sym, start, end):
            for off in cuts[bisect.bisect_left(cuts, start):bisect.bisect_left(cuts, end)]:
                if start < off:
                    add_plain(sym, blob[start:off])
                if off in narrow:
                    add_plain(Sym("", "", "", 0, 0, f"data:{narrow[off]}byte", False), blob[off:off + 4])
                else:
                    expr = self.pointer_expr(*pointers[off])
                    fields.append(f"    uint32_t m{len(fields)}[1];")
                    inits.append(f"    {{{expr or 0}}},")
                    self.stats["ptr_words"] += expr is not None
                start = off + 4
                sym = Sym("", sym.module, sym.section, sym.addr, sym.size, sym.attrs, False)    # past its BYTE_WORDS
            if start < end:
                add_plain(sym, blob[start:end])

        def add_plain(sym, raw):
            typ, count, vals = self.member(sym, raw, resolver)
            fields.append(f"    {typ} m{len(fields)}[{count}];")
            inits.append("    {" + ",\n     ".join(
                ", ".join(vals[i:i + 8]) for i in range(0, len(vals), 8)) + "},")

        pos = 0
        for i, s in enumerate(syms):
            start = s.addr - base
            limit = syms[i + 1].addr - base if i + 1 < len(syms) else len(blob)
            if start < pos:
                continue    # a second name for the same address
            if start > pos:
                add(Sym("", s.module, s.section, base + pos, 0, "data:byte", False), pos, start)
            end = min(start + s.size, limit) if s.size else limit
            if end > start:
                add(s, start, end)
            pos = max(end, start)
        if pos < len(blob):
            add(Sym("", "", "", base + pos, 0, "data:byte", False), pos, len(blob))
        self.lines += ["struct __attribute__((packed)) " + cid + "_t {"] + fields + ["};",
                       f"struct {cid}_t {cid} __attribute__((aligned(32))) = {{"] + inits + ["};"]
        self.stats["bytes"] += len(blob)

    def label(self, name, cid, offset):
        name = asm_name(name)
        self.lines.append(f'__asm__(".globl \\"{name}\\"\\n.set \\"{name}\\", {cid} + 0x{offset:X}");')
        self.stats["symbols"] += 1


def asm_name(name):
    """mwcc's local "@1": the compilers print it unquoted in a pointer, and ARM
    assemblers start a comment at "@" (a null pointer, no error)."""
    return name.replace("@", "port_at_")


def string_words(raw):
    """Indices of the 32-bit words of a table that hold text.

    shortcut: a guess from the bytes (NUL-terminated, zero-padded to a word;
    under 4 characters only when it starts in lower case or with "%", or next to
    other text: 0x42480000 is 50.0f);
    give the string its own symbol in symbols.txt if one is misread."""
    words, i = set(), 0
    while i + 4 <= len(raw):
        end = raw.find(b"\0", i)
        stop = (end + 4) & ~3
        s = raw[i:end] if end >= 0 else b""
        if (s and all(0x20 <= c < 0x7F or c in b"\t\n\r" for c in s) and not any(raw[end:stop])
                and (len(s) >= 4 or (len(s) >= 2 and (s[:1].islower() or s[:1] == b"%")))):
            words.update(range(i // 4, stop // 4))
            i = stop
        else:
            i += 4
    # 1 to 3 characters of any kind ("UI", "HUD", "1st") count next to other text,
    # except the three that are floats wherever they occur there: 0.5, 1000.0, 60.0
    short = {i // 4 for i in range(0, len(raw) - 3, 4) if re.fullmatch(rb"[ -~\t\n\r]{1,3}\0{1,3}", raw[i:i + 4])
             and raw[i:i + 4] not in (b"?\0\0\0", b"Dz\0\0", b"Bp\0\0")}
    while more := {i for i in short - words if i - 1 in words or i + 1 in words}:
        words |= more
    return words


def self_check():
    raw = b"igMetaField\0" + bytes.fromhex("801F9EF8" "42480000" "00000001") + b"id\0\0%s\n\0"
    assert string_words(raw) == {0, 1, 2, 6, 7}
    assert string_words(b"UI\0\0Common\0\0" + bytes.fromhex("00000001" "42480000")) == {0, 1, 2}
    assert string_words(b"font" + bytes.fromhex("00000000" "3F000000")) == {0, 1}
    assert [Sym(n, "dol", ".data", 0, 8, "", True).data_width() for n in ("__lower_map", "lbl_8022D210", "x")] == [1, 2, 4]
    slash = DataWriter().member(Sym("lbl_1_data_1AF94", "rel", ".data", 0, 0, "", False), b"/\0\0\0\0\0\0\1", lambda v: None)[2]
    assert [int(v, 16).to_bytes(4, sys.byteorder) for v in slash] == [b"/\0\0\0", (1).to_bytes(4, sys.byteorder)]
    if sys.byteorder == "little":
        assert swap_structs(bytes(range(16)), "IH2xI4B") == bytes([3, 2, 1, 0, 5, 4, 0, 0, 11, 10, 9, 8, 12, 13, 14, 15])
    igb = bytes(0x28) + IGB_MAGIC
    assert DataWriter().member(Sym("a", "rel", ".rodata", 0, 0, "", False), igb, None)[0] == "uint8_t"
    w = DataWriter()
    syms = [Sym("a", "dol", ".data", 0x100, 4, "", True), Sym("b", "dol", ".data", 0x108, 2, "data:string", True)]
    w.emit_region("r", 0x100, bytes(range(1, 13)), syms, lambda v: None)
    assert w.lines[1:5] == ["    uint32_t m0[1];", "    uint8_t m1[4];", "    uint8_t m2[2];", "    uint8_t m3[2];"]
    w = DataWriter()
    w.emit_region("r", 0, bytes(12), [Sym("a", "rel", ".data", 0, 10, "", True)], lambda v: None, {4: ("t", 8)})
    assert w.lines[1:5] == ["    uint8_t m0[4];", "    uint32_t m1[1];", "    uint8_t m2[2];", "    uint8_t m3[2];"]
    assert "gc_tgt_0 + 0x8" in "".join(w.lines)
    w = DataWriter()
    w.emit_region("r", 0, bytes(0x53C) + b"%s %s\0\1\0" + bytes(4),
                  [Sym("lbl_1_data_9210", "rel", ".data", 0, 0, "", False)], lambda v: None)
    assert w.lines[2:5] == ["    uint8_t m1[4];", "    uint8_t m2[4];", "    uint32_t m3[1];"] and "0x73, 0x00, 0x01, 0x00" in "".join(w.lines)


def main():
    self_check()
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--out", required=True)
    ap.add_argument("--provided", required=True, help="names defined by the generated data")
    ap.add_argument("--report", required=True)
    ap.add_argument("--cxx", default="g++")
    ap.add_argument("--arch-flags", default="")
    ap.add_argument("--objects-file", required=True)
    ap.add_argument("--dol", default="orig/GCNE7D/sys/main.dol")
    ap.add_argument("--rel", default="orig/GCNE7D/sys/main.rel")
    ap.add_argument("--symbols", default="config/GCNE7D/symbols.txt")
    ap.add_argument("--symbols-rel", default="config/GCNE7D/symbols_rel.txt")
    ap.add_argument("--splits-rel", default="config/GCNE7D/splits_rel.txt")
    ap.add_argument("--pointer-size", type=int, default=4, choices=(4, 8),
                    help="size of a pointer in the port build (4 = ILP32, the real layout; 8 = host-dev smoke build)")
    args = ap.parse_args()
    arch = args.arch_flags.split()

    out = Path(args.out)
    out.parent.mkdir(parents=True, exist_ok=True)

    # 1. the symbols the linked objects reference and nobody defines
    names = [l.strip() for l in Path(args.objects_file).read_text().splitlines() if l.strip()]
    objs = [Path(o) for o in names if Path(o).is_file()]
    if not objs:
        sys.exit("gen_data: no object files found in " + args.objects_file)
    defined, undefined = set(), set()
    functions = set()   # external functions only: port_ctors links against them
    for batch in gen_stubs.batches(objs):
        for n, t, _ in nm(batch):
            if t == "U":
                undefined.add(n)
            elif t not in ("w", "v"):
                defined.add(n)
                if t == "T":
                    functions.add(n)
    need = {n for n in undefined - defined if not n.startswith("port_")}
    host, missing = host_exports(args.cxx, arch)
    if missing:
        need = {n for n in need if DECOMP_LIKE.match(n) and not HOST_LIKE.match(n)}
    else:
        need = {n for n in need if n not in host and not HOST_LIKE.match(n)}
    calls, _ = call_targets(objs, "-m32" in arch)

    # 2. the symbol table: DOL absolute, REL section-relative
    table = {}
    load_symbols(args.symbols, "dol", table)
    load_symbols(args.symbols_rel, "rel", table)
    for n in sorted(need):
        if n not in table:
            infer_rel_symbol(n, table)

    dol = DolImage(args.dol) if Path(args.dol).is_file() else None
    rel = RelImage(args.rel, args.splits_rel) if Path(args.rel).is_file() else None

    # sorted symbol lists for nearest-symbol pointer resolution
    dol_syms = sorted((s.addr, s.name) for s in table.values() if s.module == "dol")
    dol_addrs = [a for a, _ in dol_syms]
    rel_by_section = {}
    for s in table.values():
        if s.module == "rel":
            rel_by_section.setdefault(s.section, []).append((s.addr, s.name))
    for v in rel_by_section.values():
        v.sort()

    def resolve_dol(v):
        if dol is None or not dol.mapped(v):
            return None
        i = bisect.bisect_right(dol_addrs, v) - 1
        if i < 0:
            return None
        a, n = dol_syms[i]
        return (n, v - a)

    def rel_pointers(section):
        """Offset -> (symbol, delta) of the relocated words of a REL section.

        The retail file keeps those words at zero; the targets are only in the
        relocation table."""
        out = {}
        for off, (module, target_section, addend) in rel.pointers.get(section, {}).items():
            if module == 0:
                tgt = resolve_dol(addend)
            else:
                lst = rel_by_section.get(target_section, [])
                i = bisect.bisect_right(lst, (addend, "\x7f")) - 1
                tgt = (lst[i][1], addend - lst[i][0]) if i >= 0 else None
            if tgt is None:
                w.stats["ptr_unmapped"] += 1
            else:
                out[off] = tgt
        return out

    # 3. emit
    w = DataWriter(args.pointer_size)
    provided = []
    regions = {}    # retail section -> C object that holds it
    skipped = {"bss (gen_stubs zero-fills)": [], "no symbol info": [],
               "no file bytes": [], "not data": []}
    # Pointer words are emitted as expressions naming their target symbol, so
    # every data target must be defined too or it stays a guarded data stub
    # (a crash the first time the table is read). Walk the targets to a
    # closure, in the order the objects are emitted.
    pending = sorted(need)
    queued = set(pending)
    for n in pending:   # grows while it is walked
        s = table.get(n)
        header = 0
        if s is None and n.startswith("_ZTV"):
            # A host vptr is _ZTVx + 8 (offset-to-top, typeinfo): make that the mwcc table.
            s, header = table.get("__vt__" + n[4:]), 8
        if s is None:
            skipped["no symbol info"].append(n)
            continue
        if s.is_bss():
            skipped["bss (gen_stubs zero-fills)"].append(n)
            continue
        if s.section not in FILE_SECTIONS:
            skipped["not data"].append(n)
            continue
        image = dol if s.module == "dol" else rel
        region = image.region(s) if image is not None else -1
        if region is None:
            skipped["bss (gen_stubs zero-fills)"].append(n)
            continue
        if region == -1:
            skipped["no file bytes"].append(n)
            continue
        base, size, off = region
        key = (s.module, base if s.module == "dol" else s.section)
        if key not in regions:
            regions[key] = cid = f"gc_region_{len(regions)}"
            inside = sorted((x for x in table.values() if x.module == s.module
                             and base <= x.addr < base + size
                             and (s.module == "dol" or x.section == s.section)),
                            key=lambda x: (x.addr, -x.size))
            n_targets = len(w.targets)
            if s.module == "dol":
                w.emit_region(cid, base, image.blob[off:off + size], inside, resolve_dol)
            else:
                w.emit_region(cid, base, image.blob[off:off + size], inside, lambda v: None,
                              rel_pointers(s.section))
            for target in list(w.targets)[n_targets:]:
                if target not in queued and target not in defined:
                    queued.add(target)
                    pending.append(target)
        w.label(n, regions[key], s.addr - base - header)
        provided.append(n)

    # Static constructors: __init_cpp runs the .ctors table of the DOL, then
    # _prolog that of the REL. mwcc fills it from ctor_ref variables, which the
    # host compiler drops, so rebuild it from the image, in retail order.
    ctors = []
    if dol is not None:
        s = table["_ctors"]
        base, size, off = dol.region(s)
        for i in range(s.addr - base, size, 4):
            v = struct.unpack_from(">I", dol.blob, off + i)[0]
            if v:
                ctors.append(resolve_dol(v)[0])
    if rel is not None:
        ctors += [n for _, (n, _) in sorted(rel_pointers(".ctors").items())]
    linked = [n for n in ctors if n in functions]
    w.lines.append("")
    w.lines += [f'extern void port_ctor_{i}(void) __asm__("{n}");' for i, n in enumerate(linked)]
    w.lines.append("void (*const port_ctors[])(void) = {%s0};"
                   % "".join(f"port_ctor_{i}, " for i in range(len(linked))))

    # 4. write the files
    hdr = ["/* Generated by port/tools/gen_data.py from the user's own main.dol/main.rel.",
           " * Do not edit; do not commit (it contains game data). */",
           "#include <stdint.h>", ""]
    for name, cid in w.targets.items():
        hdr.append(f'extern char {cid}[] __asm__("{asm_name(name)}");')
    if w.targets:
        hdr.append("")
    out.write_text("\n".join(hdr + w.lines) + "\n")
    Path(args.provided).write_text("\n".join(provided) + ("\n" if provided else ""))

    rep = ["# data loaded from the user's main.dol/main.rel (generated, not committed)",
           f"# provided: {len(provided)} symbols, {w.stats['bytes']} bytes, "
           f"{w.stats['ptr_words']} pointer words relocated"
           f", {w.stats['ptr_unmapped']} without a target symbol"]
    if dol is None or rel is None:
        rep.append(f"# main.dol: {'found' if dol else 'MISSING'}, main.rel: {'found' if rel else 'MISSING'}"
                   " - missing modules are not loaded")
    rep.append("")
    rep.append(f"## static constructors: {len(linked)} of {len(ctors)} in port_ctors; the rest have no function "
               "of that name (host C++ initializers, or no C yet)")
    rep += [n for n in ctors if n not in functions]
    rep.append("")
    rep.append("## provided")
    rep += provided
    rep.append("")
    rep.append("## not provided (gen_stubs.py keeps them)")
    for why, lst in skipped.items():
        if lst:
            rep.append(f"# {why}: {len(lst)}")
            rep += lst
    Path(args.report).write_text("\n".join(rep) + "\n")
    print(f"data: {len(provided)} symbols, {w.stats['bytes']} bytes, "
          f"{w.stats['ptr_words']} pointer words")


if __name__ == "__main__":
    main()
