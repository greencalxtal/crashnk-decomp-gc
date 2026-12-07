#!/usr/bin/env python3
"""Minimal deterministic ELF32 (little/big endian) parser for ET_REL objects.

pyelftools mis-parses some dtk-generated objects (section-name corruption
caused by shared stream offsets), so we parse the handful of things we need
ourselves with struct: section headers, symbol table and relocation sections.
"""
import struct


class Section:
    __slots__ = ("index", "name", "type", "flags", "offset", "size",
                 "link", "info", "entsize", "addr")

    def __init__(self, **kw):
        for k in self.__slots__:
            setattr(self, k, kw.get(k))

    def is_exec(self):
        return self.flags & 0x4 and self.type == 1  # SHF_EXECINSTR, PROGBITS

    def read(self, data):
        return data[self.offset:self.offset + self.size]


def parse_sections(data):
    """Parse section headers of an ELF32 file. Returns (sections, secdata)."""
    if data[:4] != b"\x7fELF":
        raise ValueError("not ELF")
    ei_class, ei_data = data[4], data[5]
    if ei_class != 1:
        raise ValueError("not ELF32")
    end = "<" if ei_data == 1 else ">"
    e_shoff, = struct.unpack_from(end + "I", data, 0x20)
    e_shentsize, e_shnum, e_shstrndx = struct.unpack_from(end + "HHH", data, 0x2E)
    secs = []
    raw = []
    for i in range(e_shnum):
        (sh_name, sh_type, sh_flags, sh_addr, sh_offset, sh_size,
         sh_link, sh_info, sh_align, sh_entsize) = struct.unpack_from(
            end + "10I", data, e_shoff + i * e_shentsize)
        raw.append((sh_name, sh_type, sh_flags, sh_addr, sh_offset, sh_size,
                    sh_link, sh_info, sh_entsize))
        secs.append(Section(index=i, type=sh_type, flags=sh_flags, addr=sh_addr,
                            offset=sh_offset, size=sh_size, link=sh_link,
                            info=sh_info, entsize=sh_entsize))
    # section name string table
    strsec = secs[e_shstrndx] if e_shstrndx < len(secs) else None
    for s, (sh_name, *_rest) in zip(secs, raw):
        s.name = _cstr(data, strsec.offset + sh_name) if strsec else ""
    return secs, end


def _cstr(data, off):
    end = data.find(b"\0", off)
    return data[off:end].decode("latin-1")


class Obj:
    """Parsed ET_REL object: sections + symbols + relocations."""

    def __init__(self, path):
        with open(path, "rb") as f:
            self.data = f.read()
        self.sections, self.end = parse_sections(self.data)
        self.by_name = {}
        for s in self.sections:
            if s.name:
                self.by_name.setdefault(s.name, s)
        self.symbols = self._parse_symbols()
        self.relocs = self._parse_relocs()

    def _parse_symbols(self):
        symtab = self.by_name.get(".symtab")
        if symtab is None:
            return []
        strsec = self.sections[symtab.link]
        end = self.end
        out = []
        n = symtab.size // 16 if symtab.entsize in (0, 16) else symtab.size // symtab.entsize
        for i in range(n):
            off = symtab.offset + i * 16
            st_name, st_value, st_size, st_info, _o, st_shndx = struct.unpack_from(
                end + "IIIBBH", self.data, off)
            name = _cstr(self.data, strsec.offset + st_name)
            out.append({"name": name, "value": st_value, "size": st_size,
                        "type": st_info & 0xF, "shndx": st_shndx,
                        "bind": st_info >> 4})
        return out

    def _parse_relocs(self):
        """Return {section_name: [(r_offset, r_type), ...]} for .rela.<sec>."""
        out = {}
        self.reloc_detail = {}
        for s in self.sections:
            if s.type != 4 or not s.name.startswith(".rela."):  # SHT_RELA
                continue
            target = s.name[5:]  # ".rela.text" -> ".text"
            entries = []
            detail = []
            n = s.size // 12 if s.entsize in (0, 12) else s.size // s.entsize
            for i in range(n):
                r_offset, r_info, _r_addend = struct.unpack_from(
                    self.end + "IIi", self.data, s.offset + i * 12)
                entries.append((r_offset, r_info & 0xFF))
                detail.append({"off": r_offset, "type": r_info & 0xFF,
                               "sym": r_info >> 8, "addend": _r_addend})
            out[target] = entries
            self.reloc_detail[target] = detail
        return out

    def relocs_with_symbols(self, sec_name):
        """Relocations of `sec_name` resolved to {'name', 'sym_value', ...}."""
        out = []
        for r in self.reloc_detail.get(sec_name, []):
            sym = self.symbols[r["sym"]] if r["sym"] < len(self.symbols) else None
            out.append({
                "off": r["off"],
                "type": r["type"],
                "addend": r["addend"],
                "sym_name": sym["name"] if sym else "",
                "sym_value": sym["value"] if sym else 0,
                "sym_shndx": sym["shndx"] if sym else 0,
            })
        return out

    def functions(self):
        """Per-function records in every executable PROGBITS section."""
        # 2-byte-field relocation types (R_PPC_ADDR16_LO/HI/HA, EMB_SDA21...):
        # the field sits in the upper half of the instruction word
        TYPES_2B = {2, 3, 4, 5, 6, 109}
        result = []
        for sec in self.sections:
            if not sec.is_exec() or sec.size == 0:
                continue
            data = sec.read(self.data)
            relocs = self.relocs.get(sec.name, [])
            for sym in self.symbols:
                if sym["type"] != 2:        # STT_FUNC
                    continue
                if sym["shndx"] != sec.index:
                    continue
                size = sym["size"]
                if size == 0:
                    continue
                start = sym["value"]
                body = bytearray(data[start:start + size])
                mbody = bytearray(body)
                nrel = 0
                for off, rtype in relocs:
                    if not (start <= off < start + size):
                        continue
                    nrel += 1
                    if rtype in TYPES_2B:
                        # 2-byte field: dtk emits the word offset, mwcc the
                        # field offset; normalise to the field position
                        pos = off if off % 4 == 2 else off + 2
                        if start <= pos + 2 <= start + size:
                            rel = pos - start
                            mbody[rel:rel + 2] = b"\0\0"
                    else:
                        rel = off - start
                        mbody[rel:rel + 4] = b"\0\0\0\0"
                import hashlib
                result.append({
                    "name": sym["name"],
                    "sec": sec.name,
                    "off": start,
                    "size": size,
                    "nrel": nrel,
                    "sha1": hashlib.sha1(bytes(body)).hexdigest(),
                    "msha1": hashlib.sha1(bytes(mbody)).hexdigest(),
                })
        return result


if __name__ == "__main__":
    import sys
    for path in sys.argv[1:]:
        obj = Obj(path)
        fns = obj.functions()
        print(f"{path}: {len(obj.sections)} sections, {len(obj.symbols)} syms, "
              f"{len(fns)} funcs")
        for fn in fns[:5]:
            print("   ", fn["name"], fn["sec"], hex(fn["off"]), fn["size"], fn["nrel"])
