"""Minimal reader for big-endian ELF32 PowerPC files (objects and linked images)."""
import struct

SHT_SYMTAB, SHT_STRTAB, SHT_RELA, SHT_NOBITS = 2, 3, 4, 8
SHF_WRITE, SHF_ALLOC, SHF_EXEC = 1, 2, 4
STB_LOCAL, STB_GLOBAL, STB_WEAK = 0, 1, 2
STT_NOTYPE, STT_OBJECT, STT_FUNC, STT_SECTION = 0, 1, 2, 3
SHN_UNDEF, SHN_ABS, SHN_COMMON = 0, 0xFFF1, 0xFFF2

R_PPC_ADDR32 = 1
R_PPC_ADDR24 = 2
R_PPC_ADDR16 = 3
R_PPC_ADDR16_LO = 4
R_PPC_ADDR16_HI = 5
R_PPC_ADDR16_HA = 6
R_PPC_ADDR14 = 7
R_PPC_REL24 = 10
R_PPC_REL14 = 11
R_PPC_REL32 = 26
R_PPC_EMB_SDA21 = 109


class Section:
    __slots__ = ("index", "name", "type", "flags", "addr", "size", "align", "data", "relocs", "link", "info")

    @property
    def is_alloc(self):
        return bool(self.flags & SHF_ALLOC)

    @property
    def is_exec(self):
        return bool(self.flags & SHF_EXEC)

    @property
    def is_write(self):
        return bool(self.flags & SHF_WRITE)

    @property
    def is_bss(self):
        return self.type == SHT_NOBITS


class Symbol:
    __slots__ = ("index", "name", "value", "size", "bind", "type", "shndx")

    def __repr__(self):
        return f"Symbol({self.name}, {self.value:#x}, sec={self.shndx})"


class Reloc:
    __slots__ = ("offset", "type", "sym", "addend")


class Elf:
    def __init__(self, path, relocs=True, reloc_sections=None):
        self.path = str(path)
        with open(path, "rb") as f:
            raw = f.read()
        if raw[:4] != b"\x7fELF" or raw[4] != 1 or raw[5] != 2:
            raise ValueError(f"{path}: not a big-endian ELF32 file")
        (self.e_type, _, _, self.entry, _, shoff, _, _, _, _, shentsize, shnum, shstrndx) = struct.unpack_from(
            ">HHIIIIIHHHHHH", raw, 16)
        self.sections = []
        for i in range(shnum):
            s = Section()
            (name, s.type, s.flags, s.addr, off, s.size, s.link, s.info, s.align, _) = struct.unpack_from(
                ">IIIIIIIIII", raw, shoff + i * shentsize)
            s.index = i
            s.name = name
            s.data = b"" if s.type == SHT_NOBITS else raw[off:off + s.size]
            s.relocs = []
            self.sections.append(s)
        names = self.sections[shstrndx].data
        for s in self.sections:
            s.name = names[s.name:names.index(b"\0", s.name)].decode()
        self.symbols = []
        for s in self.sections:
            if s.type != SHT_SYMTAB:
                continue
            strings = self.sections[s.link].data
            for i in range(s.size // 16):
                y = Symbol()
                name, y.value, y.size, info, _, y.shndx = struct.unpack_from(">IIIBBH", s.data, i * 16)
                y.index = i
                y.name = strings[name:strings.index(b"\0", name)].decode(errors="replace")
                y.bind, y.type = info >> 4, info & 15
                self.symbols.append(y)
        if not relocs:
            return
        for s in self.sections:
            if s.type != SHT_RELA:
                continue
            target = self.sections[s.info]
            if reloc_sections is not None and target.name not in reloc_sections:
                continue
            for off, info, addend in struct.iter_unpack(">IIi", s.data):
                r = Reloc()
                r.offset, r.sym, r.type, r.addend = off, info >> 8, info & 255, addend
                target.relocs.append(r)

    def section(self, name):
        for s in self.sections:
            if s.name == name:
                return s
        return None
