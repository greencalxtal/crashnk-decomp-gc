#!/usr/bin/env python3
"""Recover the retail data ranges (.data/.bss/.sdata/.sbss/.sdata2) of an SDK unit.

Code can be matched byte-for-byte, but a vendored C unit only links into the
retail image when its *data* sections also land on the right addresses (the
`rand.c` / `next` lesson).  A dtk split has no per-object data boundaries, so
this tool recovers them from two authoritative sources:

  1. the relocation targets of our retail `.text` objects: dtk names data
     symbols `<name>_<address>` (or `lbl_<address>`), and the code that
     references them sits in the unit's `.text` region;
  2. our own compiled unit object, whose data-symbol offsets are known.

`base = retail_address - object_offset` must agree for every anchor; the four
sections are then checked for size and (for initialised sections) byte
equality against the retail split objects, relocation fields masked.

Usage:
  python3 scripts/sdk_datamap.py OBJ.o --text 0x800846B4-0x80085F14 \
      [--symbols config/GCNE7D/symbols.txt]
"""
import argparse
import collections
import glob
import json
import os
import re
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)
from sdk_elf import Obj  # noqa: E402

OBJ_DIR = os.path.join(ROOT, "build/GCNE7D/obj")
SECTIONS = (".data", ".bss", ".sdata", ".sbss", ".sdata2", ".sbss2")
ALIGN = {".data": 8, ".bss": 32, ".sdata": 8, ".sbss": 32,
         ".sdata2": 32, ".sbss2": 32}
RE_NAMED = re.compile(r"^(.*)_([0-9A-Fa-f]{8})$")
RE_STATIC = re.compile(r"^(.*)\$\d+$")


def norm_name(n):
    """`cmdTypeAndStatus$371` -> `cmdTypeAndStatus` (mwcc static counter)."""
    m = RE_STATIC.match(n)
    return m.group(1) if m else n


def load_retail():
    """{section: (base, bytes)} for the retail split data objects."""
    out = {}
    for path in sorted(glob.glob(os.path.join(OBJ_DIR, "auto_*_*.o"))):
        m = re.search(r"auto_\d+_([0-9A-Fa-f]{8})_(\w+)\.o$", os.path.basename(path))
        if not m:
            continue
        base, sec = int(m.group(1), 16), "." + m.group(2)
        if sec not in SECTIONS:
            continue
        obj = Obj(path)
        s = obj.by_name.get(sec)
        if s is None or s.size == 0:
            continue
        out[sec] = (base, s.read(obj.data), obj)
    return out


def symbols_table(path):
    ents = []
    for line in open(path):
        m = re.match(r"(\S+) = \.(\w+):0x([0-9A-Fa-f]+);(.*)", line)
        if not m:
            continue
        rest = m.group(4)
        sz = re.search(r"size:0x([0-9A-Fa-f]+)", rest)
        ents.append({"name": m.group(1), "sec": "." + m.group(2),
                     "addr": int(m.group(3), 16),
                     "size": int(sz.group(1), 16) if sz else None})
    ents.sort(key=lambda e: e["addr"])
    return ents


def find_symbol(ents, sec, addr):
    lo, hi = 0, len(ents) - 1
    while lo <= hi:
        mid = (lo + hi) // 2
        if ents[mid]["addr"] < addr:
            lo = mid + 1
        elif ents[mid]["addr"] > addr:
            hi = mid - 1
        else:
            return ents[mid]
    return None


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("obj")
    ap.add_argument("--text", required=True, help="retail .text range 0xSTART-0xEND")
    ap.add_argument("--symbols", default=os.path.join(ROOT, "config/GCNE7D/symbols.txt"))
    ap.add_argument("--json")
    ap.add_argument("--set", action="append", default=[],
                    help="force a placement when no anchor/content match is "
                         "possible, e.g. --set .sbss=0x80297948")
    args = ap.parse_args()

    lo, hi = [int(x, 16) for x in args.text.split("-")]
    uobj = Obj(args.obj)
    retail = load_retail()
    ents = symbols_table(args.symbols)

    # --- anchors: data symbols referenced from the unit's retail code ---
    anchors = collections.defaultdict(list)   # section -> [(our_off, addr)]
    sec_refs = collections.defaultdict(set)    # section -> {retail addr}
    our_syms = collections.defaultdict(dict)  # section -> name -> (off,size)
    for s in uobj.symbols:
        if s["size"] == 0 or s["shndx"] >= len(uobj.sections):
            continue
        sec = uobj.sections[s["shndx"]].name
        if sec in SECTIONS:
            our_syms[sec][s["name"]] = (s["value"], s["size"])

    for path in sorted(glob.glob(os.path.join(OBJ_DIR, "auto_*_text.o"))):
        m = re.search(r"auto_\d+_([0-9A-Fa-f]{8})_text\.o$", os.path.basename(path))
        if not m:
            continue
        base = int(m.group(1), 16)
        obj = Obj(path)
        sec = obj.by_name.get(".text")
        if sec is None or base + sec.size <= lo or base >= hi:
            continue
        for r in obj.relocs_with_symbols(".text"):
            a = base + r["off"]
            if not (lo <= a < hi):
                continue
            nm = r["sym_name"]
            mn = RE_NAMED.match(nm)
            if mn:
                t = int(mn.group(2), 16)
                for s in SECTIONS:
                    if retail and s in retail and retail[s][0] <= t < retail[s][0] + len(retail[s][1]):
                        sec_refs[s].add(t)
            if mn:
                name, addr = mn.group(1), int(mn.group(2), 16)
                for s in SECTIONS:
                    # exact name first; then tolerate a different mwcc static
                    # counter (`cmdTypeAndStatus$371` vs `$372`) by picking the
                    # numerically closest counter
                    cands2 = []
                    if name in our_syms[s]:
                        cands2.append((name, our_syms[s][name][0]))
                    else:
                        base_name = norm_name(name)
                        m_n = re.search(r"\$(\d+)$", name)
                        want = int(m_n.group(1)) if m_n else None
                        best = None
                        for oname, (off, _sz) in our_syms[s].items():
                            if norm_name(oname) != base_name:
                                continue
                            m_o = re.search(r"\$(\d+)$", oname)
                            d = abs((int(m_o.group(1)) if m_o else 0) - (want or 0))
                            if best is None or d < best[0]:
                                best = (d, oname, off)
                        if best:
                            cands2.append((best[1], best[2]))
                    for oname, off in cands2:
                        anchors[s].append((nm, off, addr))
            else:
                # a real (already named) symbol: look its address up in
                # symbols.txt and match our object by name
                hits = [e for e in ents if norm_name(e["name"]) == norm_name(nm)]
                for s in SECTIONS:
                    for oname, (off, _sz) in our_syms[s].items():
                        if norm_name(oname) != norm_name(nm):
                            continue
                        for e in hits:
                            if e["sec"] == s:
                                anchors[s].append((nm, off, e["addr"]))

    # mwcc can emit several statics with the same base name (different `$N`
    # counters).  Their relative order in the section is stable, so pair them
    # positionally instead of letting equal names cross-map.
    for s in SECTIONS:
        by_base = collections.defaultdict(list)
        for nm, off, addr in anchors[s]:
            by_base[norm_name(RE_STATIC.sub(r"\1", nm))].append((nm, off, addr))
        fixed = []
        for base, items in by_base.items():
            if len(items) <= 1:
                fixed.extend(items)
                continue
            ours_uniq = sorted({o for _n, o, _a in items})
            retail_uniq = sorted({a for _n, _o, a in items})
            pair = dict(zip(ours_uniq, retail_uniq))
            for nm, off, _a in items:
                if off in pair:
                    fixed.append((nm, off, pair[off]))
        anchors[s] = fixed

    # If a section is referenced exactly once and our object defines exactly one
    # object there, they must be the same object (retail often names it lbl_*).
    for s in SECTIONS:
        if anchors[s] or len(sec_refs[s]) != 1 or len(our_syms[s]) != 1:
            continue
        addr = next(iter(sec_refs[s]))
        oname, (off, _sz) = next(iter(our_syms[s].items()))
        anchors[s].append((f"lbl_{addr:08X}", off, addr))

    forced = {}
    for item in args.set:
        sec, addr = item.split("=")
        forced[sec] = int(addr, 16)

    report = {"obj": args.obj, "text": [hex(lo), hex(hi)], "sections": {}}
    for sec in SECTIONS:
        info = our_syms[sec]
        if not info:
            continue
        sizes = {n: v[1] for n, v in info.items()}
        sec_size = uobj.by_name[sec].size
        votes = collections.Counter()
        for nm, off, addr in anchors[sec]:
            votes[addr - off] += 1
        entry = {"size": sec_size, "n_anchors": len(anchors[sec]),
                 "anchors": {nm: hex(addr) for nm, _o, addr in anchors[sec]}}

        # Fallback for initialised sections: locate our bytes in the retail
        # section directly (relocation fields masked).  This is how units whose
        # data is only touched through unnamed `lbl_*`/SDA21 symbols are
        # placed.
        content_hits = []
        if sec not in (".bss", ".sbss", ".sbss2") and sec in retail:
            rbase, rdata, _ro = retail[sec]
            ours = uobj.by_name[sec].read(uobj.data)
            ours_m = bytearray(ours)
            free = bytearray(b"\x01" * len(ours))
            for r in uobj.relocs_with_symbols(sec):
                for k in range(r["off"], min(r["off"] + 4, len(ours_m))):
                    ours_m[k] = 0
                    free[k] = 0
            for pos in range(0, len(rdata) - len(ours) + 1):
                ok = True
                for k in range(len(ours)):
                    if free[k] and ours_m[k] != rdata[pos + k]:
                        ok = False
                        break
                if ok:
                    content_hits.append(rbase + pos)
            entry["content_hits"] = [hex(h) for h in content_hits[:12]]
            entry["content_nhit"] = len(content_hits)
            if content_hits and not votes:
                votes[content_hits[0]] += 1000
        if sec in forced and sec not in [k for k in [] ]:
            votes.clear()
            votes[forced[sec]] = 1
        if votes:
            # A unit's data range must start and end on symbol boundaries of
            # the retail section, so prefer candidate bases that satisfy that
            # (the vote winner can be off when retail names a static `lbl_*`).
            align = ALIGN.get(sec, 4)
            end_size = (sec_size + align - 1) & ~(align - 1)
            sym_addrs = {e["addr"] for e in ents if e["sec"] == sec}

            def boundary_ok(b):
                return b in sym_addrs and (b + end_size) in sym_addrs

            cands_set = set(votes)
            # widen the candidate set with every symbol-aligned placement of
            # our data objects inside the retail section
            for a in sym_addrs:
                for _n, (off, _sz) in info.items():
                    cands_set.add(a - off)
            cands = sorted(cands_set,
                           key=lambda k: (-votes.get(k, 0), -boundary_ok(k), k))
            base = cands[0]
            entry["base"] = hex(base)
            entry["boundary_ok"] = boundary_ok(base)
            entry["votes"] = {hex(k): v for k, v in votes.items()}
            entry["end_size"] = hex(end_size)
            entry["range"] = [hex(base), hex(base + end_size)]
            # verify against symbols.txt boundaries
            first = find_symbol(ents, sec, base)
            entry["sym_at_base"] = first["name"] if first else None
            last = find_symbol(ents, sec, base + end_size)
            entry["sym_at_end"] = last["name"] if last else None
            # compare bytes for initialised sections
            if sec not in (".bss", ".sbss", ".sbss2") and sec in retail:
                rbase, rdata, robj = retail[sec]
                off = base - rbase
                ours = uobj.by_name[sec].read(uobj.data)
                # mask relocation fields of our object
                ours_m = bytearray(ours)
                for r in uobj.relocs_with_symbols(sec):
                    if r["off"] + 4 <= len(ours_m):
                        ours_m[r["off"]:r["off"] + 4] = b"\0\0\0\0"
                n = min(len(ours_m), len(rdata) - off)
                mism = [i for i in range(n)
                        if free[i] and ours_m[i] != rdata[off + i]]
                entry["bytes_checked"] = n
                entry["byte_mismatches"] = len(mism)
                entry["first_mismatch"] = hex(base + mism[0]) if mism else None
        report["sections"][sec] = entry

    print(f"== {args.obj}  text 0x{lo:08X}..0x{hi:08X}")
    for sec, e in report["sections"].items():
        line = f"   {sec:8} size {e['size']:#x} anchors {e['n_anchors']}"
        if "base" in e:
            line += (f" -> 0x{int(e['base'],16):08X}..0x{int(e['range'][1],16):08X}"
                     f" sym@base={e['sym_at_base']} sym@end={e.get('sym_at_end')}")
            if "bytes_checked" in e:
                line += (f" bytes {e['bytes_checked']:#x} mism "
                         f"{e['byte_mismatches']}")
        print(line)
    if args.json:
        with open(args.json, "w") as f:
            json.dump(report, f, indent=1)
    return 0


if __name__ == "__main__":
    sys.exit(main())
