#!/usr/bin/env python3
"""DOL-side vtable / class-name analysis for the F3 symbolization pass.

Unlike the REL (which stores zero at pointer sites), the DOL is fully
relocated, so ``.data``/``.rodata`` words hold *real* virtual addresses:

  * a run of words pointing into ``.text`` is a **vtable** (or a function
    table), and its address is the ``__vt__`` symbol;
  * the class-name strings (``ig*``) referenced by ctors/getMetaObject code
    sit in ``.data`` as ``data:string`` objects.

This tool (stdlib only, never writes symbols):

  1. parses ``main.dol`` (same layout code as ``name_from_strings.py``);
  2. classifies every word of ``.data``/``.rodata``/``.sdata`` as
     TEXT (points into .text), STR (points at a string start), NULL or RAW;
  3. extracts runs of >= 4 consecutive TEXT words -> vtable candidates;
  4. extracts ig*/vv* class-name strings and their referencing functions
     (lis/addi pairs in .text, resolved via ``config/GCNE7D/symbols.txt``);
  5. for each class-name string, reports the referencing functions together
     with every TEXT-pointer label those functions load, so the vtable
     assigned in the ctor can be identified.

Usage:
    python3 scripts/dol_vtables.py                       # summary
    python3 scripts/dol_vtables.py --vtables-out /tmp/opencode/dol_vtables.tsv \
        --classes-out /tmp/opencode/dol_classes.tsv
"""

from __future__ import annotations

import argparse
import re
import struct
from pathlib import Path

DOL_SECTIONS = [
    ".init", ".text", None, None, None, None, None,
    "extab", "extabindex", ".ctors", ".dtors", ".rodata", ".data", ".bss",
    ".sdata", ".sbss", ".sdata2", ".bss2",
]
STRING_SECTIONS = [".rodata", ".data", ".sdata", ".sdata2"]
DATA_SECTIONS = [".rodata", ".data", ".sdata", ".sdata2"]
CLASS_RE = re.compile(r"^(?:ig|vv)[A-Za-z0-9_]+$")


def load_dol(path):
    dol = Path(path).read_bytes()
    text_off = [int.from_bytes(dol[i:i + 4], "big") for i in range(0, 0x1C, 4)]
    text_addr = [int.from_bytes(dol[i:i + 4], "big") for i in range(0x48, 0x64, 4)]
    text_size = [int.from_bytes(dol[i:i + 4], "big") for i in range(0x90, 0xAC, 4)]
    data_off = [int.from_bytes(dol[i:i + 4], "big") for i in range(0x1C, 0x48, 4)]
    data_addr = [int.from_bytes(dol[i:i + 4], "big") for i in range(0x64, 0x90, 4)]
    data_size = [int.from_bytes(dol[i:i + 4], "big") for i in range(0xAC, 0xD8, 4)]
    sections = {}
    for name, off, addr, size in zip(DOL_SECTIONS, text_off + data_off,
                                     text_addr + data_addr, text_size + data_size):
        if name and size:
            sections[name] = (off, addr, size)
    return dol, sections


def extract_strings(dol, sections, min_len=4):
    strings = {}  # addr -> text
    for name in STRING_SECTIONS:
        if name not in sections:
            continue
        off, addr, size = sections[name]
        blob = dol[off:off + size]
        for m in re.finditer(rb"[\x20-\x7e]{%d,}" % min_len, blob):
            strings[addr + m.start()] = m.group().decode("latin1")
    return strings


def parse_symbols(path):
    """[(name, section, addr, size, rawline)] for every symbol line."""
    pat = re.compile(
        r"^(\S+) = (\.[A-Za-z0-9_]+):(0x[0-9A-Fa-f]+);"
        r"(.*?type:(\w+))?(.*?size:(0x[0-9A-Fa-f]+))?"
    )
    out = []
    for line in Path(path).read_text().splitlines():
        m = re.match(r"^(\S+) = (\.[A-Za-z0-9_]+):(0x[0-9A-Fa-f]+);", line)
        if not m:
            continue
        name, sec, addr = m.group(1), m.group(2), int(m.group(3), 16)
        ts = re.search(r"size:(0x[0-9A-Fa-f]+)", line)
        out.append((name, sec, addr, int(ts.group(1), 16) if ts else 0, line))
    return out


def sext16(v):
    return v - 0x10000 if v & 0x8000 else v


def referenced_labels(code, fn_addr, labels_by_addr):
    """(lis/addi + lis/ori) pairs -> addresses resolved to symbol labels.

    Only the base register must match (``addi rD, rA, lo`` with rD != rA is
    the common CodeWarrior form).
    """
    out = set()
    words = [struct.unpack_from(">I", code, i)[0]
             for i in range(0, len(code) - 3, 4)]
    for i, w in enumerate(words):
        if (w >> 26) != 15:
            continue
        rt = (w >> 21) & 0x1F
        hi = w & 0xFFFF
        for w2 in words[i + 1:i + 5]:
            op = w2 >> 26
            if op == 14 and ((w2 >> 16) & 0x1F) == rt:
                target = ((hi << 16) + sext16(w2 & 0xFFFF)) & 0xFFFFFFFF
                if target in labels_by_addr:
                    out.add(target)
            elif op == 24 and ((w2 >> 16) & 0x1F) == rt:
                target = ((hi << 16) | (w2 & 0xFFFF)) & 0xFFFFFFFF
                if target in labels_by_addr:
                    out.add(target)
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--dol", default="orig/GCNE7D/sys/main.dol")
    ap.add_argument("--symbols", default="config/GCNE7D/symbols.txt")
    ap.add_argument("--vtables-out", default=None)
    ap.add_argument("--classes-out", default=None)
    ap.add_argument("--min-run", type=int, default=4,
                    help="min consecutive .text pointers for a vtable candidate")
    ap.add_argument("--xrefs-out", default=None,
                    help="TSV of corrected full string-xref scan")
    args = ap.parse_args()

    if args.xrefs_out:
        xref_strings(args)
        return

    dol, sections = load_dol(args.dol)
    strings = extract_strings(dol, sections)
    syms = parse_symbols(args.symbols)
    labels_by_addr = {a: (n, sz) for n, s, a, sz, _ in syms
                      if s != ".text"}
    text_start, text_size = sections[".text"][1], sections[".text"][2]
    text_end = text_start + text_size

    # -- classify data words ------------------------------------------------
    # For every data-section word: is it a pointer into .text, a string, etc.
    vtable_runs = []   # (section, addr, size_words, [targets])
    for name in DATA_SECTIONS:
        if name not in sections:
            continue
        off, addr, size = sections[name]
        blob = dol[off:off + size]
        n_words = size // 4
        flags = []  # 1 = .text pointer, 0 = anything else
        for i in range(n_words):
            val = struct.unpack_from(">I", blob, i * 4)[0]
            flags.append(1 if text_start <= val < text_end else 0)
        i = 0
        while i < n_words:
            if flags[i] == 0:
                i += 1
                continue
            j = i
            while j < n_words and flags[j] == 1:
                j += 1
            run = j - i
            if run >= args.min_run:
                targets = [struct.unpack_from(">I", blob, (i + k) * 4)[0]
                           for k in range(run)]
                vtable_runs.append((name, addr + i * 4, run, targets))
            i = j

    print(f"DOL text: {text_start:#x}-{text_end:#x}")
    print(f"vtable/function-table candidates (>= {args.min_run} .text ptrs): "
          f"{len(vtable_runs)}")

    if args.vtables_out:
        with open(args.vtables_out, "w") as f:
            f.write("section\taddr\tsize_words\tfirst_fn\tlast_fn\n")
            for name, addr, run, targets in vtable_runs:
                f.write(f"{name}\t0x{addr:X}\t{run}\t"
                        f"0x{targets[0]:X}\t0x{targets[-1]:X}\n")
        print(f"wrote {args.vtables_out}")

    # -- class-name strings -------------------------------------------------
    # class string addr -> text
    class_strings = {a: t for a, t in strings.items() if CLASS_RE.match(t)}
    print(f"ig*/vv* identifier strings: {len(class_strings)}")

    # -- functions referencing class strings --------------------------------
    funcs = [(n, s, a, sz) for n, s, a, sz, ln in syms
             if s in sections and "type:function" in next(
                 (ln for nn, ss, aa, _, ln in syms if aa == a and nn == n), "")]
    # simpler: re-parse with type
    funcs = []
    for line in Path(args.symbols).read_text().splitlines():
        m = re.match(r"^(\S+) = (\.[A-Za-z0-9_]+):(0x[0-9A-Fa-f]+);", line)
        if not m or "type:function" not in line:
            continue
        funcs.append((m.group(1), m.group(2), int(m.group(3), 16)))

    refs = {}  # string_addr -> {fn: set(label_addr)}
    for fn, sec, addr in funcs:
        if sec not in sections:
            continue
        off, base, size = sections[sec]
        # find this function's size from symbol list
        fsz = next((sz for n, s, a, sz, _ in syms if s == sec and a == addr), 0)
        if not fsz:
            continue
        code = dol[off + (addr - base): off + (addr - base) + fsz]
        labels = referenced_labels(code, addr, labels_by_addr)
        for la in labels:
            if la in class_strings:
                refs.setdefault(la, {}).setdefault((fn, sec, addr, fsz),
                                                   set()).add(la)

    # For each referenced class string, also collect *all* data labels each
    # referencing function touches (to spot the vtable store).
    rows = []
    for saddr, fnmap in sorted(refs.items()):
        text = class_strings[saddr]
        for (fn, sec, addr, fsz), _ in fnmap.items():
            off, base, size = sections[sec]
            code = dol[off + (addr - base): off + (addr - base) + fsz]
            all_labels = referenced_labels(code, addr, labels_by_addr)
            text_ptrs = sorted(la for la in all_labels
                               if la in strings)
            fn_ptrs = sorted(la for la in all_labels if la not in strings)
            rows.append((text, saddr, fn, sec, addr, fsz, text_ptrs, fn_ptrs))

    if args.classes_out:
        with open(args.classes_out, "w") as f:
            f.write("class_string\tstring_addr\tfunction\tfn_addr\tfn_size\t"
                    "str_labels\tdata_labels\n")
            for text, saddr, fn, sec, addr, fsz, text_ptrs, fn_ptrs in rows:
                f.write(f"{text}\t0x{saddr:X}\t{fn}\t{sec}:0x{addr:X}\t"
                        f"0x{fsz:X}\t"
                        f"{'|'.join(f'0x{p:X}' for p in text_ptrs)}\t"
                        f"{'|'.join(f'0x{p:X}' for p in fn_ptrs)}\n")
        print(f"wrote {args.classes_out} ({len(rows)} rows)")

    # console summary: only classes whose string is referenced from code
    by_class = {}
    for text, saddr, fn, sec, addr, fsz, text_ptrs, fn_ptrs in rows:
        by_class.setdefault(text, []).append((fn, sec, addr, fsz))
    for text in sorted(by_class):
        fns = ", ".join(f"{fn}@0x{a:X}" for fn, _, a, _ in by_class[text])
        print(f"  {text}: {fns}")


def xref_strings(args):
    """Full string-xref scan with the corrected lis/addi pairing.

    Writes a TSV (function, fn_addr, fn_size, strings) like
    ``name_from_strings.py`` but catching the ``addi rD, rA, lo`` form the
    original scanner misses.  String starts are detected directly in the
    section bytes, not only at dtk labels.
    """
    import bisect

    dol, sections = load_dol(args.dol)
    strings = extract_strings(dol, sections)
    string_starts = set(strings)
    funcs = []
    for line in Path(args.symbols).read_text().splitlines():
        m = re.match(r"^(\S+) = (\.[A-Za-z0-9_]+):(0x[0-9A-Fa-f]+);", line)
        if not m or "type:function" not in line:
            continue
        sz = re.search(r"size:(0x[0-9A-Fa-f]+)", line)
        funcs.append((m.group(1), m.group(2), int(m.group(3), 16),
                      int(sz.group(1), 16) if sz else 0))
    funcs.sort(key=lambda f: (f[2]))
    starts = [f[2] for f in funcs]

    rows = []
    for fname, sec, addr, size in funcs:
        if sec not in sections or not size:
            continue
        off, base, _ = sections[sec]
        code = dol[off + (addr - base): off + (addr - base) + size]
        found = {}
        words = [struct.unpack_from(">I", code, i)[0]
                 for i in range(0, len(code) - 3, 4)]
        n = len(words)
        for i, w in enumerate(words):
            if (w >> 26) != 15:
                continue
            rt = (w >> 21) & 0x1F
            hi = w & 0xFFFF
            for j in range(i + 1, min(i + 5, n)):
                w2 = words[j]
                op = w2 >> 26
                if op == 14 and ((w2 >> 16) & 0x1F) == rt:
                    target = ((hi << 16) + sext16(w2 & 0xFFFF)) & 0xFFFFFFFF
                elif op == 24 and ((w2 >> 16) & 0x1F) == rt:
                    target = ((hi << 16) | (w2 & 0xFFFF)) & 0xFFFFFFFF
                else:
                    continue
                if target in string_starts:
                    found.setdefault(target, strings[target])
        if found:
            rows.append((fname, sec, addr, size, sorted(found.items())))

    out = args.xrefs_out
    with open(out, "w") as f:
        f.write("function\tsection:addr\tsize\tstrings\n")
        for fname, sec, addr, size, items in rows:
            strs = "<br>".join(t[:100].replace("|", "\\|").replace("\t", " ")
                               for _, t in items) or "-"
            f.write(f"{fname}\t{sec}:0x{addr:08X}\t0x{size:X}\t{strs}\n")
    print(f"wrote {out} ({len(rows)} functions with string refs)")
    return len(rows)


if __name__ == "__main__":
    main()
