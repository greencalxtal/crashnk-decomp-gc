#!/usr/bin/env python3
"""Cross-reference engine class-name strings in the REL to pointer tables and code.

The game code lives in ``main.rel``: a Metrowerks PowerPC **REL module** (not an
ELF file), version 3, module id 1.  There is no symbol table and no DWARF, so the
only way to recover class/method names is to find who references the ``ig*`` /
``vv*`` strings in ``.rodata``/``.data``.

`main.rel` stores *zero* at every pointer site; real values are only in the
relocation table, which is delta-encoded and grouped per source section:

    u32 word0 = (delta_u16 << 16) | (type_u8 << 8) | target_section_u8
    u32 word1 = addend (offset inside target_section)

    type 202 -> start of a source-section group (target_section = source section)
    type 201 -> "advance offset" pad entry (delta is 0xFFFF; no symbol)
    type 203 -> end of this module's relocation stream

Pointers are type 1 (``R_PPC_ADDR32``); code references are a type 6/4
(``ADDR16_HA``/``ADDR16_LO``) pair inside ``.text``.  Once the stream is decoded
we get, for every word, ``(target_section, addend)`` -- i.e. the linker-fixed
pointer value -- without patching anything.

This tool (stdlib only):

  1. parses the REL header + section table (``numSections`` = 22 entries, only
     the non-empty ones carry data);
  2. decodes the module's own relocation stream and rebuilds the pointer map;
  3. extracts printable strings from ``.rodata``/``.data`` (default filter:
     identifier-like ``ig*``/``vv*`` names -- the engine class names);
  4. for each string finds the data words that point at it and dumps a
     +/-window of words around the reference, each word classified as a
     function, another string, data, bss, raw integer, or "outside";
  5. (optional) finds ``lis``/``addi`` pairs in ``.text`` that address the
     string and resolves the enclosing function from ``build/.../config.json``;
  6. (optional) writes string->function name candidates.

Usage:
    python3 scripts/rel_table_xrefs.py
    python3 scripts/rel_table_xrefs.py --all-strings \
        --out /tmp/opencode/rel_xrefs_all.tsv \
        --candidates-out /tmp/opencode/rel_name_candidates.tsv

Output columns (TSV):
    string_name  string_addr  ref_addr  section  contexto

Addresses use ``.section:0xOFFSET``; the dtk label for e.g. ``.data:0x470`` is
``lbl_1_data_470`` (see ``config/GCNE7D/symbols.txt``).
"""

from __future__ import annotations

import argparse
import bisect
import json
import re
import struct
import sys
from pathlib import Path

REL_DEFAULT = Path("orig/GCNE7D/sys/main.rel")
CONFIG_DEFAULT = Path("build/GCNE7D/config.json")
OUT_DEFAULT = Path("/tmp/opencode/rel_xrefs.tsv")

# Relocation types seen in this module (Nintendo/REL numbering).
RELOC_TYPES = {
    0: "NONE",
    1: "ADDR32",
    2: "ADDR24",
    3: "ADDR16",
    4: "ADDR16_LO",
    5: "ADDR16_HI",
    6: "ADDR16_HA",
    7: "ADDR14",
    8: "ADDR14_BRTAKEN",
    9: "REL24",
    10: "REL14",
    201: "OFFSET_ADVANCE",
    202: "SECTION_START",
    203: "MODULE_END",
}

# Fallback names for the non-empty sections (the REL has no section-name table).
SECTION_ORDER = [".text", ".ctors", ".dtors", ".rodata", ".data", ".bss"]
DATA_SECTIONS = {".ctors", ".dtors", ".rodata", ".data", ".sdata", ".sdata2"}
POINTER_SECTIONS = {".ctors", ".dtors", ".rodata", ".data"}
STRING_SECTIONS = {".rodata", ".data", ".sdata", ".sdata2"}

PRINTABLE = re.compile(rb"[\x20-\x7e]{4,}")
IDENT_IG = re.compile(r"^(?:ig|vv)[A-Za-z0-9_]+$")


class RelModule:
    """Minimal parser for a Metrowerks GameCube REL module."""

    def __init__(self, path: Path):
        self.path = Path(path)
        self.data = self.path.read_bytes()
        (self.module_id, self.bss_size, self.rel_offset, self.imp_offset,
         self.imp_size) = self._header()
        self.sections = self._sections()
        self.imports = self._imports()
        self.relocs = self._relocations()

    # -- header ---------------------------------------------------------
    def _header(self):
        d = self.data
        magic = struct.unpack_from(">I", d, 0)[0]
        if magic != 1:
            raise SystemExit(
                f"{self.path}: module id {magic} != 1; this is not the main.rel "
                "of GCNE7D (or it is a DOL/ELF, not a REL)"
            )
        num_sections = struct.unpack_from(">I", d, 0xC)[0]
        sec_info = struct.unpack_from(">I", d, 0x10)[0]
        version = struct.unpack_from(">I", d, 0x1C)[0]
        bss_size = struct.unpack_from(">I", d, 0x20)[0]
        rel_offset = struct.unpack_from(">I", d, 0x24)[0]
        imp_offset = struct.unpack_from(">I", d, 0x28)[0]
        imp_size = struct.unpack_from(">I", d, 0x2C)[0]
        if version != 3:
            raise SystemExit(f"{self.path}: REL version {version} != 3")
        self.num_sections = num_sections
        self.sec_info_offset = sec_info
        return magic, bss_size, rel_offset, imp_offset, imp_size

    # -- sections -------------------------------------------------------
    def _sections(self):
        d = self.data
        raw = []
        for i in range(self.num_sections):
            off, size = struct.unpack_from(">II", d, self.sec_info_offset + 8 * i)
            raw.append({"index": i, "offset": off & ~3, "size": size,
                        "exec": bool(off & 1)})
        live = [s for s in raw if s["size"]]
        if not live:
            raise SystemExit("no non-empty sections")
        # .text is the executable section; the rest follow in link order.
        text = [s for s in live if s["exec"]]
        if len(text) != 1:
            raise SystemExit(f"expected exactly one executable section, got {len(text)}")
        names = [n for n in SECTION_ORDER if n != ".text"]
        text = text[0]
        text["name"] = ".text"
        rest = [s for s in live if s is not text]
        for sec, name in zip(rest, names):
            sec["name"] = name
        for sec in live:
            sec["has_data"] = sec["offset"] != 0 and sec["name"] != ".bss"
        self.section_by_name = {s["name"]: s for s in live}
        self.section_by_index = {s["index"]: s for s in live}
        self._bytes_cache = {}
        return live

    def section_name(self, index):
        sec = self.section_by_index.get(index)
        return sec["name"] if sec else f"S{index}"

    def section_bytes(self, name):
        if name in self._bytes_cache:
            return self._bytes_cache[name]
        sec = self.section_by_name.get(name)
        if not sec or not sec["has_data"]:
            return b""
        blob = self.data[sec["offset"]:sec["offset"] + sec["size"]]
        self._bytes_cache[name] = blob
        return blob

    # -- imports --------------------------------------------------------
    def _imports(self):
        d = self.data
        out = []
        for i in range(self.imp_size // 8):
            module_id, offset = struct.unpack_from(">II", d, self.imp_offset + 8 * i)
            out.append({"module_id": module_id, "offset": offset})
        return out

    def self_reloc_range(self):
        """[start, end) of this module's own relocation stream."""
        start = self.rel_offset
        end = len(self.data)
        for imp in self.imports:
            if imp["offset"] > start:
                end = min(end, imp["offset"])
        return start, end

    # -- relocations ----------------------------------------------------
    def _relocations(self):
        """Decode the module's own stream -> {src_section: {offset: (type, tgt, addend)}}.

        Entries are grouped per *source* section (marker 202).  ``delta`` is
        relative to the previous offset in the same group, so offsets are
        accumulated.  Marker 201 only advances the offset (used when the first
        relocation of a section is > 0xFFFF).
        """
        start, end = self.self_reloc_range()
        d = self.data
        relocs = {}
        src = None
        offset = 0
        pos = start
        stats = {"entries": 0, "relocs": 0, "skips": 0, "orphans": 0}
        while pos + 8 <= end:
            word0, addend = struct.unpack_from(">II", d, pos)
            pos += 8
            delta = word0 >> 16
            rtype = (word0 >> 8) & 0xFF
            target = word0 & 0xFF
            stats["entries"] += 1
            if rtype == 203:
                break
            if rtype == 202:
                src = target
                offset = 0
                continue
            offset += delta
            if rtype == 201:
                stats["skips"] += 1
                continue
            if src is None:
                stats["orphans"] += 1
                continue
            tab = relocs.setdefault(src, {})
            if offset in tab:
                raise SystemExit(
                    f"duplicate reloc at section {src} +0x{offset:X}; decoding is wrong"
                )
            tab[offset] = (rtype, target, addend)
            stats["relocs"] += 1
        self.reloc_stats = stats
        # sanity: every relocation must land inside its source section
        for sec_index, tab in relocs.items():
            sec = self.section_by_index.get(sec_index)
            if sec is None or not tab:
                continue
            bad = [o for o in tab if o >= sec["size"]]
            if bad:
                raise SystemExit(
                    f"section {self.section_name(sec_index)}: {len(bad)} relocations "
                    f"outside the section (first 0x{bad[0]:X})"
                )
        return relocs

    # -- helpers --------------------------------------------------------
    def words(self, section_name):
        """Yield (offset, raw_word) for a data section."""
        sec = self.section_by_name.get(section_name)
        if not sec or not sec["has_data"]:
            return
        blob = self.section_bytes(section_name)
        for off in range(0, len(blob) - 3, 4):
            yield off, struct.unpack_from(">I", blob, off)[0]

    def pointer(self, section_name, offset):
        """Resolved pointer at (section, offset), or None.

        Returns (target_section, addend) for R_PPC_ADDR32 words, else None.
        """
        rel = self.relocs.get(self.section_by_name[section_name]["index"] if
                              section_name in self.section_by_name else -1, {})
        ent = rel.get(offset)
        if ent and ent[0] == 1:
            return ent[1], ent[2]
        return None


def section_of_index(mod, idx):
    return mod.section_name(idx)


class StringTable:
    def __init__(self, mod: RelModule, sections, pattern=None, min_len=4):
        self.mod = mod
        self.entries = []          # (section, offset, text)
        self.by_start = {}         # (section, offset) -> text
        printable = re.compile(rb"[\x20-\x7e]{%d,}" % min_len)
        for name in sections:
            sec = mod.section_by_name.get(name)
            if not sec or not sec["has_data"]:
                continue
            blob = mod.section_bytes(name)
            for m in printable.finditer(blob):
                text = m.group().decode("latin-1")
                if pattern is not None and not pattern.match(text):
                    continue
                key = (name, m.start())
                self.entries.append((name, m.start(), text))
                self.by_start[key] = text
        self.entries.sort()

    def name_at(self, section, offset):
        return self.by_start.get((section, offset))


class FunctionNames:
    """Resolve .text offsets to function names.

    First choice is the dtk disassembly in ``build/GCNE7D/main_rel/asm``: every
    blob carries ``.fn fn_1_XXXX`` / ``.endfn`` delimiters, which gives the real
    boundaries (~12k functions).  Fallback is ``config.json``'s unit list.
    """

    def __init__(self, config_path: Path | None, asm_dir: Path | None):
        self.units = []            # sorted (start, end, name)
        self.exact = {}            # start -> name
        if asm_dir and Path(asm_dir).is_dir():
            self._load_asm(Path(asm_dir))
        if not self.units and config_path and Path(config_path).exists():
            self._load_config(Path(config_path))
        self.units.sort()
        for start, end, name in self.units:
            self.exact[start] = name
        self.starts = [u[0] for u in self.units]

    def _load_asm(self, asm_dir: Path):
        for path in sorted(asm_dir.glob("*.s")):
            text = path.read_text(errors="ignore")
            for m in re.finditer(r"^\.fn (fn_1_([0-9A-F]+)),[^\n]*\n(.*?)^\.endfn",
                                 text, re.M | re.S):
                start = int(m.group(2), 16)
                nbytes = sum(4 for ln in m.group(3).splitlines()
                             if re.match(r"^/\* [0-9A-F]{8} [0-9A-F]{8} ", ln))
                self.units.append((start, start + nbytes, f"fn_1_{m.group(2)}"))

    def _load_config(self, config_path: Path):
        cfg = json.loads(config_path.read_text())
        for module in cfg.get("modules", []):
            if module.get("kind") != "rel":
                continue
            for unit in module.get("units", []):
                m = re.match(r"auto_(?:fn|00)_([0-9A-F]+)_text", unit["name"])
                if not m:
                    continue
                start = int(m.group(1), 16)
                end = start + unit.get("code_size", 0)
                self.units.append((start, end, unit["name"]))
        for i, (start, end, name) in enumerate(self.units):
            m = re.match(r"auto_fn_1_([0-9A-F]+)_text", name)
            if m:
                self.units[i] = (start, end, f"fn_1_{m.group(1)}")

    def name(self, offset):
        if offset in self.exact:
            return self.exact[offset]
        i = bisect.bisect_right(self.starts, offset) - 1
        if i < 0:
            return f"fn_1_{offset:X}"
        start, end, unit = self.units[i]
        if offset < end:
            return f"{unit}+0x{offset - start:X}"
        return f"fn_1_{offset:X}"


def classify_word(mod, strings, section_name, offset, raw, funcs, window_lo,
                  window_hi, ref_offset):
    """Human/TSV description of one word in the context window."""
    ptr = mod.pointer(section_name, offset)
    if ptr is not None:
        tgt_idx, addend = ptr
        tgt = mod.section_name(tgt_idx)
        if tgt == ".text":
            return f"FN:{funcs.name(addend)}"
        text = strings.name_at(tgt, addend)
        if text is not None:
            text = text.replace("\t", " ")[:48]
            return f'STR:"{text}"'
        if tgt == ".bss":
            return f"BSS:+0x{addend:X}"
        return f"DAT:{tgt}+0x{addend:X}"
    # Non-ADDR32 relocation (HA/LO inside code or odd word) or plain data.
    sec = mod.section_by_name.get(section_name)
    if sec is not None:
        ent = mod.relocs.get(sec["index"], {}).get(offset)
        if ent:
            return f"RELOC:{RELOC_TYPES.get(ent[0], ent[0])}:+0x{ent[2]:X}"
    if raw == 0:
        return "0"
    # printable run starting exactly here?
    blob = mod.section_bytes(section_name)
    if offset < len(blob):
        m = re.match(rb"[\x20-\x7e]{4,}", blob[offset:offset + 48])
        if m and blob[offset] >= 0x20:
            return 'ASC:"%s"' % m.group().decode("latin-1").replace("\t", " ")[:40]
    return f"RAW:0x{raw:X}"


def scan(mod: RelModule, strings: StringTable, args):
    """Yield TSV rows for every reference to a filtered string."""
    funcs = FunctionNames(Path(args.config) if args.config else None,
                          Path(args.asm_dir) if args.asm_dir else None)
    # index: (target section, offset) -> [(source section, offset)]
    refs = {}
    for sec_name in sorted(POINTER_SECTIONS):
        sec = mod.section_by_name.get(sec_name)
        if not sec:
            continue
        tab = mod.relocs.get(sec["index"], {})
        for off, (rtype, tgt, addend) in tab.items():
            if rtype != 1:
                continue
            key = (mod.section_name(tgt), addend)
            if key in strings.by_start:
                refs.setdefault(key, []).append((sec_name, off))

    rows = []
    for sec_name, off, text in strings.entries:
        key = (sec_name, off)
        for ref_sec, ref_off in sorted(refs.get(key, [])):
            lo = ref_off - args.window
            hi = ref_off + args.window
            words = []
            sec = mod.section_by_name[ref_sec]
            lo = max(0, (lo // 4) * 4)
            hi = min(sec["size"] - 4, hi)
            for w in range(lo, hi + 1, 4):
                raw = struct.unpack_from(">I", mod.section_bytes(ref_sec), w)[0]
                mark = "*" if w == ref_off else ""
                desc = classify_word(mod, strings, ref_sec, w, raw, funcs,
                                     lo, hi, ref_off)
                words.append(f"{w - ref_off:+d}{mark}={desc}")
            rows.append((text, f"{sec_name}:0x{off:X}", f"{ref_sec}:0x{ref_off:X}",
                         ref_sec, " ".join(words)))

    if args.include_code:
        # .text: an ADDR16_HA relocation to the string, inside a function.
        text_sec = mod.section_by_name[".text"]
        ha = {}
        for off, (rtype, tgt, addend) in mod.relocs.get(text_sec["index"], {}).items():
            if rtype != 6:
                continue
            key = (mod.section_name(tgt), addend)
            if key in strings.by_start:
                ha.setdefault(key, []).append(off)
        for sec_name, off, text in strings.entries:
            for ref_off in sorted(ha.get((sec_name, off), [])):
                fn = funcs.name(ref_off)
                rows.append((text, f"{sec_name}:0x{off:X}", f".text:0x{ref_off:X}",
                             ".text", f"code_ref fn={fn}"))
    rows.sort(key=lambda r: (r[0], r[2]))
    return rows


def write_candidates(rows, path: Path):
    """Map enclosing function -> strings it references (name candidates)."""
    seen = {}
    for text, saddr, raddr, sec, ctx in rows:
        m = re.search(r"fn=(\S+)", ctx)
        fn = None
        if m:
            fn = m.group(1)
        elif sec in POINTER_SECTIONS:
            continue
        if fn and fn.startswith("fn_1_"):
            seen.setdefault(fn, {})
            seen[fn][text] = saddr
    lines = ["# function\tstring\tstring_addr\tsuggestion"]
    def key(name):
        m = re.match(r"fn_1_([0-9A-F]+)", name)
        return int(m.group(1), 16) if m else 0
    for fn in sorted(seen, key=key):
        items = sorted(seen[fn].items())
        for text, saddr in items:
            if "::" in text:
                sug = text
            elif IDENT_IG.match(text):
                sug = text
            else:
                sug = text
            lines.append(f"{fn}\t{text}\t{saddr}\t{sug}")
    Path(path).parent.mkdir(parents=True, exist_ok=True)
    Path(path).write_text("\n".join(lines) + "\n")
    return len(seen)


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--rel", default=str(REL_DEFAULT))
    ap.add_argument("--config", default=str(CONFIG_DEFAULT),
                    help="dtk config.json (function names); '' to disable")
    ap.add_argument("--asm-dir", default="build/GCNE7D/main_rel/asm",
                    help="dtk disassembly dir with .fn/.endfn markers; '' to disable")
    ap.add_argument("--out", default=str(OUT_DEFAULT))
    ap.add_argument("--window", type=lambda s: int(s, 0), default=0x40,
                    help="words dumped on each side of a reference (default 0x40)")
    ap.add_argument("--min-len", type=int, default=4)
    ap.add_argument("--all-strings", action="store_true",
                    help="do not filter to ig*/vv* identifier names")
    ap.add_argument("--no-code", dest="include_code", action="store_false",
                    help="only data pointer tables, skip lis/addi xrefs")
    ap.add_argument("--candidates-out", default=None,
                    help="optional TSV of function -> referenced string names")
    args = ap.parse_args(argv)

    rel = Path(args.rel)
    if not rel.exists():
        raise SystemExit(f"{rel} not found (extract the ISO first)")
    mod = RelModule(rel)

    print(f"module id {mod.module_id}, {len(mod.sections)} non-empty sections, "
          f"{mod.reloc_stats['relocs']} self relocations "
          f"({mod.reloc_stats['skips']} offset pads)")
    for sec in mod.sections:
        print(f"  [{sec['index']:2}] {sec['name']:<8} off=0x{sec['offset']:06X} "
              f"size=0x{sec['size']:06X} {'exec' if sec['exec'] else ''}")
    print("  imports: " + ", ".join(
        f"module {i['module_id']} @0x{i['offset']:X}" for i in mod.imports))

    pattern = None if args.all_strings else IDENT_IG
    strings = StringTable(mod, STRING_SECTIONS, pattern, args.min_len)
    print(f"strings: {len(strings.entries)} "
          f"({'all' if args.all_strings else 'ig*/vv* identifier-like'})")

    rows = scan(mod, strings, args)
    out = Path(args.out)
    out.parent.mkdir(parents=True, exist_ok=True)
    with out.open("w") as f:
        f.write("string_name\tstring_addr\tref_addr\tsection\tcontexto\n")
        for row in rows:
            f.write("\t".join(row) + "\n")
    data_rows = sum(1 for r in rows if r[3] != ".text")
    code_rows = len(rows) - data_rows
    print(f"references: {data_rows} data-pointer words, {code_rows} code (lis/addi) sites")
    print(f"unique strings referenced: "
          f"{len({(r[0], r[1]) for r in rows})}")
    print(f"wrote {out} ({len(rows)} rows)")

    if args.candidates_out:
        n = write_candidates(rows, Path(args.candidates_out))
        print(f"wrote {args.candidates_out} ({n} functions with name candidates)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
