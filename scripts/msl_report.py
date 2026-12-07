#!/usr/bin/env python3
"""Classify msl_transfer.py results against retail function boundaries and
produce the candidate symbols file + coverage stats.

Inputs:  build/f2/msl/results.json, config/GCNE7D/symbols.txt,
         config/GCNE7D/symbols_rel.txt
Outputs: build/f2/msl/classified.tsv (one row per unique match),
         build/f2/msl/exact.tsv (full-function matches),
         config/GCNE7D/symbols_msl_candidates.txt (dtk symbols.txt format),
         build/f2/msl/coverage.json (per-file + bucket coverage).
"""

import bisect
import json
import re
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent

SYMBOL_RX = re.compile(
    r"^(\S+)\s*=\s*\.(\w+):0x([0-9A-Fa-f]+);.*?type:function size:0x([0-9A-Fa-f]+)")
MIN_SIZE = 0x10   # matches shorter than this are weak identification evidence
BUCKET = 0x8000   # coverage histogram bucket


def load_symbols(path):
    out = []
    for line in path.read_text().splitlines():
        m = SYMBOL_RX.match(line)
        if m:
            out.append((int(m.group(3), 16), int(m.group(4), 16),
                        "." + m.group(2), m.group(1)))
    return out


class FuncIndex:
    """interval lookup over (addr, size, sec, name) tuples."""

    def __init__(self, symbols):
        self.starts = []
        self.entries = []
        for a, size, sec, name in symbols:
            self.starts.append(a)
            self.entries.append((a, size, sec, name))
        pairs = sorted(zip(self.starts, self.entries))
        self.starts = [p[0] for p in pairs]
        self.entries = [p[1] for p in pairs]
        self.max_len = max((e[1] for e in self.entries), default=0)

    def find(self, addr):
        i = bisect.bisect_right(self.starts, addr) - 1
        best = None
        while i >= 0 and addr - self.starts[i] <= self.max_len:
            st, size, sec, name = self.entries[i]
            if st <= addr < st + size and (best is None or size < best[1]):
                best = (st, size, sec, name)
            i -= 1
        return best


# Boilerplate-only words (prologue/epilogue with 16-bit displacement stripped).
# A function whose non-masked words are all of this shape cannot be identified
# from bytes alone: it matches every generic stub in the image.
BOILER_TOP16 = {0x9421, 0x9001, 0x8001, 0x3821}          # stwu/stw/lwz/addi (r1)
BOILER_EXACT = {0x7C0802A6, 0x7C0803A6, 0x4E800020, 0x60000000}  # mflr/mtlr/blr/nop


def nontrivial_words(data: bytes, masks: dict) -> int:
    n = 0
    for i in range(len(data) // 4):
        if i in masks:
            continue
        w = int.from_bytes(data[i * 4:i * 4 + 4], "big")
        if w in BOILER_EXACT or (w & 0xFFFF0000) >> 16 in BOILER_TOP16:
            continue
        n += 1
    return n


def load_nontrivial(results):
    """{file: {func_name: nontrivial_word_count}} from the compiled objects."""
    cache = {}
    for res in results:
        var = res.get("variant")
        if not var:
            cache[res["file"]] = {}
            continue
        stem = Path(res["file"]).stem
        obj = ROOT / "build/f2/msl/obj" / f"{stem}_{var}.o"
        m = {}
        if obj.is_file():
            try:
                import sys
                sys.path.insert(0, str(ROOT / "scripts"))
                from msl_transfer import extract_functions
                for f in extract_functions(obj):
                    m[f["name"]] = nontrivial_words(f["data"], f["masks"])
            except Exception as e:
                print(f"warn: {obj}: {e}")
        cache[res["file"]] = m
    return cache


def main():
    import argparse
    ap = argparse.ArgumentParser()
    ap.add_argument("--results", default="build/f2/msl/results.json")
    ap.add_argument("--out-prefix", default="exact")
    ap.add_argument("--no-candidates", action="store_true")
    args = ap.parse_args()
    results_path = ROOT / args.results
    out_dir = results_path.parent
    results = json.loads(results_path.read_text())
    dol_syms = load_symbols(ROOT / "config/GCNE7D/symbols.txt")
    rel_syms = load_symbols(ROOT / "config/GCNE7D/symbols_rel.txt")
    symtab = {"dol": FuncIndex(dol_syms), "rel": FuncIndex(rel_syms)}
    nontriv = load_nontrivial(results)

    exact = {}        # (module, addr) -> (name, size, source_file, variant)
    classified = []
    for res in results:
        for f in res["funcs"]:
            for h in f["hits"]:
                module, addr = h["module"], h["addr"]
                sym = symtab[module].find(addr)
                if sym is None:
                    kind = "no_symbol"
                    rsym = ""
                    rsize = 0
                else:
                    sa, ssize, sec, sname = sym
                    rsize = ssize
                    rsym = sname
                    if addr == sa and ssize == f["size"]:
                        kind = "exact"
                    elif addr == sa:
                        kind = "prefix"
                    else:
                        kind = "embedded"
                classified.append((module, addr, f["name"], f["size"],
                                   res["file"], res["variant"], kind,
                                   rsym, rsize))
                if kind != "exact":
                    continue
                nt = nontriv.get(res["file"], {}).get(f["name"], 0)
                if nt < 3 or f["size"] < MIN_SIZE:
                    kind = "trivial"  # boilerplate-only shape: no identification value
                    classified[-1] = (module, addr, f["name"], f["size"],
                                      res["file"], res["variant"], kind,
                                      rsym, rsize)
                    continue
                if (module, addr) not in exact:
                    exact[(module, addr)] = (f["name"], f["size"],
                                             res["file"], res["variant"])

    with (out_dir / f"{args.out_prefix}_classified.tsv").open("w") as fh:
        fh.write("module\taddr\tcompiled_name\tcompiled_size\tsource\tvariant\t"
                 "kind\tretail_symbol\tretail_size\n")
        for row in sorted(classified, key=lambda r: (r[0], r[1], r[4])):
            fh.write("\t".join(map(str, row)) + "\n")
    with (out_dir / f"{args.out_prefix}_exact.tsv").open("w") as fh:
        fh.write("module\taddr\tname\tsize\tsource_file\tvariant\n")
        for (m, a), (n, s, src, var) in sorted(exact.items()):
            fh.write(f"{m}\t{a:#x}\t{n}\t{s:#x}\t{src}\t{var}\n")

    # dtk candidate symbols file: only retail functions still fn_*/placeholder
    placeholder_rx = re.compile(r"^(fn_|lbl_|@)")
    lines = [
        "# MSL runtime transfer candidates: byte-identical full-function matches.\n"
        "# Sources: doldecomp/mkdd libs/PowerPC_EABI_Support (CC0), compiled with\n"
        "# mwcc GC/2.7 + docs/TOOLCHAIN.md runtime flags by scripts/msl_transfer.py.\n"
        "# Symbols already carrying real names are omitted (those are confirmations).\n"
        "# Merge into symbols.txt / symbols_rel.txt at coordinator's discretion.\n",
    ]
    n_cand = 0
    for (m, a), (n, s, src, var) in sorted(exact.items(),
                                           key=lambda kv: (kv[0][0], kv[0][1])):
        sym = symtab[m].find(a)
        if sym is None:
            continue
        sa, ssize, sec, sname = sym
        if not placeholder_rx.match(sname):
            continue
        if sname.startswith("@"):
            continue
        lines.append(f"{n} = {sec}:{a:#x}; // type:function size:{ssize:#x} "
                     f"scope:global\n")
        n_cand += 1
    cand_path = ROOT / "config/GCNE7D/symbols_msl_candidates.txt"
    if args.no_candidates:
        cand_path = out_dir / f"{args.out_prefix}_candidates.txt"
    cand_path.write_text("".join(lines))

    # per-file stats
    per_file = {res["file"]: dict(variant=res["variant"], matched=res["score"],
                                  total=res["n_funcs"]) for res in results}

    # coverage buckets (exact matches only)
    buckets = defaultdict(int)
    for (m, a), (n, s, src, var) in exact.items():
        buckets[f"{m}:{a // BUCKET * BUCKET:x}"] += s
    total_code = {}
    stats = dict(
        exact_count=len(exact),
        exact_bytes=sum(s for _, s, _, _ in exact.values()),
        per_file=per_file,
        buckets=dict(sorted(buckets.items())),
    )
    (out_dir / "coverage.json").write_text(json.dumps(stats, indent=1))
    print(f"exact full-function matches: {len(exact)} "
          f"({stats['exact_bytes']} bytes); candidates written: {n_cand}")


if __name__ == "__main__":
    main()
