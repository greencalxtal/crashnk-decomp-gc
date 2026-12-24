#!/usr/bin/env python3
"""Cross-reference engine strings to functions and emit symbol-name candidates.

The Velocity engine keeps function names in assert/error strings, e.g.
``igArenaMemoryPool::checkHeap(E69): ...``. With no DWARF and no map file, the
way to recover names is to find which function references each string.

This tool scans every function of a DOL for ``lis``/``addi`` (and ``lis``/``ori``)
address pairs that land on a string literal, follows one level of pointer
indirection through tables in ``.data``/``.rodata``, and writes a Markdown
report of candidates. It never edits ``symbols.txt``: names are applied by hand
after review.

Usage:
    python3 scripts/name_from_strings.py                # main.dol -> build/GCNE7D/name_from_strings.md
    python3 scripts/name_from_strings.py --min-len 8 --out /tmp/report.md
"""

import argparse
import re
from pathlib import Path

# DOL section order as interpreted by dtk.
DOL_SECTIONS = [
    ".init", ".text", None, None, None, None, None,
    "extab", "extabindex", ".ctors", ".dtors", ".rodata", ".data", ".bss",
    ".sdata", ".sbss", ".sdata2", ".bss2",
]

# Sections scanned for printable string literals.
STRING_SECTIONS = {".rodata", ".data", ".sdata", ".sdata2"}
# Sections whose contents are treated as pointer tables.
POINTER_SECTIONS = {".rodata", ".data", ".sdata", ".sdata2"}


def load_dol(path):
    dol = Path(path).read_bytes()
    text_off = [int.from_bytes(dol[i:i + 4], "big") for i in range(0, 0x1C, 4)]
    text_addr = [int.from_bytes(dol[i:i + 4], "big") for i in range(0x48, 0x64, 4)]
    text_size = [int.from_bytes(dol[i:i + 4], "big") for i in range(0x90, 0xAC, 4)]
    data_off = [int.from_bytes(dol[i:i + 4], "big") for i in range(0x1C, 0x48, 4)]
    data_addr = [int.from_bytes(dol[i:i + 4], "big") for i in range(0x64, 0x90, 4)]
    data_size = [int.from_bytes(dol[i:i + 4], "big") for i in range(0xAC, 0xD8, 4)]
    sections = {}
    for name, off, addr, size in zip(
        DOL_SECTIONS,
        text_off + data_off,
        text_addr + data_addr,
        text_size + data_size,
    ):
        if name and size:
            sections[name] = (off, addr, size)
    return dol, sections


def section_bytes(dol, sections, name):
    off, addr, size = sections[name]
    return dol[off:off + size], addr


def extract_strings(dol, sections, min_len):
    """addr -> string for printable runs in the string sections."""
    strings = {}
    for name in STRING_SECTIONS:
        if name not in sections:
            continue
        data, base = section_bytes(dol, sections, name)
        for m in re.finditer(rb"[\x20-\x7e]{%d,}" % min_len, data):
            strings[base + m.start()] = m.group().decode("latin1")
    return strings


def parse_functions(path, sections):
    """[(name, section, addr, size)] from dtk symbols.txt."""
    funcs = []
    pat = re.compile(
        r"^(\S+) = (\.[A-Za-z0-9_]+):(0x[0-9A-Fa-f]+); // type:function(?:\s+size:(0x[0-9A-Fa-f]+))?"
    )
    for line in Path(path).read_text().splitlines():
        m = pat.match(line)
        if not m:
            continue
        name, sec, addr, size = m.group(1), m.group(2), int(m.group(3), 16), m.group(4)
        if sec not in sections or size is None:
            continue
        funcs.append((name, sec, addr, int(size, 16)))
    return funcs


def sext16(v):
    return v - 0x10000 if v & 0x8000 else v


def referenced_addresses(code):
    """Addresses formed by lis/addi or lis/ori pairs inside one function."""
    out = []
    words = [int.from_bytes(code[i:i + 4], "big") for i in range(0, len(code) - 3, 4)]
    for i, w in enumerate(words):
        if (w >> 26) != 15:  # lis
            continue
        rt = (w >> 21) & 0x1F
        hi = w & 0xFFFF
        for w2 in words[i + 1:i + 5]:
            op = w2 >> 26
            if op == 14 and ((w2 >> 21) & 0x1F) == rt and ((w2 >> 16) & 0x1F) == rt:  # addi
                out.append(((hi << 16) + sext16(w2 & 0xFFFF)) & 0xFFFFFFFF)
            elif op == 24 and ((w2 >> 21) & 0x1F) == rt and ((w2 >> 16) & 0x1F) == rt:  # ori
                out.append(((hi << 16) | (w2 & 0xFFFF)) & 0xFFFFFFFF)
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--dol", default="orig/GCNE7D/sys/main.dol")
    ap.add_argument("--symbols", default="config/GCNE7D/symbols.txt")
    # Default is generated output: docs/SYMBOLS.md holds hand-written sections.
    ap.add_argument("--out", default="build/GCNE7D/name_from_strings.md")
    ap.add_argument("--min-len", type=int, default=6)
    ap.add_argument("--max-string-len", type=int, default=120)
    args = ap.parse_args()

    dol, sections = load_dol(args.dol)
    strings = extract_strings(dol, sections, args.min_len)
    funcs = parse_functions(args.symbols, sections)

    # Pointer tables: address -> string, for words that point at a string.
    ptr = {}
    for name in POINTER_SECTIONS:
        if name not in sections:
            continue
        data, base = section_bytes(dol, sections, name)
        for off in range(0, len(data) - 3, 4):
            val = int.from_bytes(data[off:off + 4], "big")
            if val in strings:
                ptr[base + off] = strings[val]

    rows = []
    for fname, sec, addr, size in funcs:
        off = sections[sec][0] + (addr - sections[sec][1])
        code = dol[off:off + size]
        direct, indirect = set(), set()
        for target in referenced_addresses(code):
            if target in strings:
                direct.add(strings[target])
            elif target in ptr:
                indirect.add(ptr[target])
        if direct or indirect:
            rows.append((fname, sec, addr, size, sorted(direct), sorted(indirect)))

    rows.sort(key=lambda r: (r[1], r[2]))
    lines = [
        "# Symbol name candidates from string cross-references",
        "",
        "Generated by `scripts/name_from_strings.py`. Evidence only: review before",
        "renaming anything in `config/GCNE7D/symbols.txt`.",
        "",
        f"- Functions scanned: {len(funcs)}",
        f"- String literals found: {len(strings)}",
        f"- Functions with at least one candidate: {len(rows)}",
        "",
        "| function | section:addr | size | direct string | via pointer |",
        "|---|---|---|---|---|",
    ]
    for fname, sec, addr, size, direct, indirect in rows:
        fmt = lambda xs: "<br>".join(
            x[:args.max_string_len].replace("|", "\\|") for x in xs
        ) or "—"
        lines.append(
            f"| `{fname}` | `{sec}:0x{addr:08X}` | `0x{size:X}` | {fmt(direct)} | {fmt(indirect)} |"
        )
    Path(args.out).parent.mkdir(parents=True, exist_ok=True)
    Path(args.out).write_text("\n".join(lines) + "\n")
    print(f"wrote {args.out}: {len(rows)} functions with candidates")


if __name__ == "__main__":
    main()
