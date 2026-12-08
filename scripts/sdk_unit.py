#!/usr/bin/env python3
"""Verify a vendored Dolphin SDK translation unit (SDK phase 2).

Compiles one `src/sdk/**` C file with a chosen mwcc version + flags and
compares *every* function of the resulting object against the retail split
objects of our image (`build/GCNE7D/obj/**/*.o`, indexed once into JSON).

A function matches when its relocation-masked sha1 and its size are identical
to a retail function (same rule as round 1: `scripts/sdk_elf.py`).

The report also verifies *placement*: the retail addresses of the matched
functions must form one contiguous range in the same order as the source
object, which is what makes the unit placeable in `splits.txt` as a single
section range.

Usage:
  # index our retail objects once (writes build/f2/sdk_unit/dol_idx.json)
  python3 scripts/sdk_unit.py --index

  # verify one unit
  python3 scripts/sdk_unit.py --src src/sdk/si/SIBios.c --cc GC/1.2.5n \
      --flags "-O4,p -inline auto -char signed -DRELEASE"

  # sweep compilers on a source file
  python3 scripts/sdk_unit.py --src ... --sweep GC/1.2.5n GC/2.7

Exit code: 0 when every function of the unit matches, 2 otherwise.
"""
import argparse
import collections
import json
import os
import re
import shlex
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)
from sdk_elf import Obj  # noqa: E402

WORK = os.path.join(ROOT, "build/f2/sdk_unit")
DOL_IDX = os.path.join(WORK, "dol_idx.json")
REL_IDX = os.path.join(WORK, "rel_idx.json")
WIBO = os.path.join(ROOT, "build/tools/wibo")
CC_DIR = os.path.join(ROOT, "build/compilers")
CC = os.path.join(CC_DIR, "{ver}/mwcceppc.exe")

DEFAULT_FLAGS = ("-O4,p -inline auto -enum int -fp hardware -Cpp_exceptions off "
                 "-nodefaults -proc gekko -align powerpc -RTTI off "
                 "-fp_contract off -fp fmadd -str reuse -char signed "
                 "-common off -use_lmw_stmw on -nosyspath")


def build_index(which):
    """Index our retail split objects with scripts/sdk_index_objects.py."""
    os.makedirs(WORK, exist_ok=True)
    if which == "dol":
        out, pattern = DOL_IDX, "build/GCNE7D/obj/*.o"
    else:
        out, pattern = REL_IDX, "build/GCNE7D/main_rel/obj/*.o"
    cmd = [sys.executable, os.path.join(HERE, "sdk_index_objects.py"),
           "--out", out, "--glob", pattern]
    subprocess.run(cmd, cwd=ROOT, check=True)
    return out


def load_index(path):
    if not os.path.exists(path):
        build_index("dol" if path == DOL_IDX else "rel")
    with open(path) as f:
        return json.load(f)


def compile_unit(src, ver, flags, out_obj, extra_includes):
    os.makedirs(os.path.dirname(out_obj), exist_ok=True)
    argv = [WIBO, CC.format(ver=ver)]
    argv += shlex.split(flags)
    # NOTE: mwcc GC ignores `-i <dir>` (dtk-template's include flag), and the
    # `-I` form only takes effect after `-I-` with the path attached, e.g.
    # `-I- -Iinclude/sdk`.  The same spelling is used in the build config.
    if extra_includes:
        argv.append("-I-")
    for inc in extra_includes:
        argv.append("-I" + inc)
    argv += ["-c", src, "-o", out_obj]
    p = subprocess.run(argv, cwd=ROOT, capture_output=True, text=True,
                       timeout=300)
    return p, out_obj


def load_retail_text():
    """(base, bytes, mask) for the whole retail .text, from the dtk objects.

    `mask[i]` is True when byte i belongs to a relocation field (those bytes
    are linker-resolved and cannot be compared at object level).
    """
    cache = os.path.join(WORK, "retail_text.bin")
    meta = os.path.join(WORK, "retail_text.json")
    if os.path.exists(cache) and os.path.exists(meta):
        with open(meta) as f:
            m = json.load(f)
        with open(cache, "rb") as f:
            data = f.read()
        return m["base"], data, bytes.fromhex(m["mask"])
    import glob
    blobs = []
    for path in glob.glob(os.path.join(ROOT, "build/GCNE7D/obj/auto_*_text.o")) + \
            glob.glob(os.path.join(ROOT, "build/GCNE7D/obj/auto_*_init.o")):
        m = re.search(r"auto_\d+_([0-9A-Fa-f]{8})_(\w+)\.o$",
                      os.path.basename(path))
        if not m:
            continue
        blobs.append((int(m.group(1), 16), path))
    blobs.sort()
    base = blobs[0][0]
    end = max(b + 0 for b, _p in blobs)
    total = 0
    for b, p in blobs:
        obj = Obj(p)
        s_ = obj.by_name.get(".text") or obj.by_name.get(".init")
        if s_ is None:
            continue
        total = max(total, b + s_.size - base)
    data = bytearray(b"\x00" * total)
    mask = bytearray(total)
    for b, p in blobs:
        obj = Obj(p)
        sec = obj.by_name.get(".text") or obj.by_name.get(".init")
        if sec is None:
            continue
        raw = sec.read(obj.data)
        off = b - base
        data[off:off + len(raw)] = raw
        for r in obj.relocs_with_symbols(sec.name):
            w = (r["off"] // 4) * 4
            for k in range(w, min(w + 4, len(raw))):
                mask[off + k] = 1
    os.makedirs(WORK, exist_ok=True)
    with open(cache, "wb") as f:
        f.write(bytes(data))
    with open(meta, "w") as f:
        json.dump({"base": base, "mask": bytes(mask).hex()}, f)
    return base, bytes(data), bytes(mask)


def block_check(fns, start, base, data, mask, retail_by_addr=None):
    """Do the object's functions, in order, byte-match retail at `start`?"""
    cur = start
    for fn in fns:
        off = cur - base
        if off < 0 or off + fn["size"] > len(data):
            return False, cur, "out of range"
        if retail_by_addr is not None:
            e = retail_by_addr.get(cur)
            if e is None or e["size"] != fn["size"]:
                return False, cur, f"not a retail function start ({fn['name']})"
        body = fn["body"]
        for i in range(0, fn["size"], 4):
            if mask[off + i]:
                continue
            if body[i:i + 4] != data[off + i:off + i + 4]:
                return False, cur, (fn["name"], hex(cur + i))
        cur += fn["size"]
    return True, cur, None


def match(fn, idx_by_key, idx_by_raw):
    cands = idx_by_key.get((fn["size"], fn["msha1"]), [])
    raw = idx_by_raw.get((fn["size"], fn["sha1"]), [])
    kind = None
    if raw:
        kind = "raw"
        cands = raw
    elif cands:
        kind = "masked"
    return kind, cands


def verify(src, ver, flags, includes, idx, out_dir=None, verbose=True):
    name = os.path.basename(src)[:-2]
    out_obj = os.path.join(out_dir or WORK, f"{name}.{ver.replace('/', '-')}.o")
    p, out_obj = compile_unit(src, ver, flags, out_obj, includes)
    if p.returncode != 0 or not os.path.exists(out_obj):
        return {"src": src, "cc": ver, "error": (p.stderr or p.stdout).strip()[-800:]}
    obj = Obj(out_obj)
    fns = obj.functions()
    idx_by_key = collections.defaultdict(list)
    for e in idx:
        idx_by_key[(e["size"], e["msha1"])].append(e)
    idx_by_raw = collections.defaultdict(list)
    for e in idx:
        idx_by_raw[(e["size"], e["sha1"])].append(e)

    rows = []
    for fn in fns:
        kind, cands = match(fn, idx_by_key, idx_by_raw)
        sec = obj.by_name.get(fn["sec"])
        body = sec.read(obj.data)[fn["off"]:fn["off"] + fn["size"]]
        rows.append({
            "name": fn["name"], "sec": fn["sec"], "size": fn["size"],
            "nrel": fn["nrel"], "ok": kind is not None, "kind": kind,
            "off": fn["off"], "body": body,
            "addrs": sorted({c["addr"] for c in cands if c.get("addr") is not None}),
            "ncand": len(cands),
        })
    ok = [r for r in rows if r["ok"]]
    bad = [r for r in rows if not r["ok"]]

    # definitive test: the object's functions, in source order, must
    # reproduce a contiguous retail byte range (relocation fields masked)
    base, rdata, rmask = load_retail_text()
    retail_by_addr = {e["addr"]: e for e in idx if e.get("addr") is not None}
    block = {"ok": False}
    seq = sorted(rows, key=lambda r: r["off"])   # emission order in .text
    if seq:
        for cand in sorted({a for a in seq[0]["addrs"]}):
            okb, end, why = block_check(seq, cand, base, rdata, rmask, retail_by_addr)
            if okb:
                block = {"ok": True, "start": cand, "end": end,
                         "size": end - cand}
                break
        else:
            # report the best-effort placement for diagnostics
            for cand in sorted({a for a in rows[0]["addrs"]}):
                okb, end, why = block_check(seq, cand, base, rdata, rmask, retail_by_addr)
                block = {"ok": False, "start": cand, "end": end, "why": why}
                break
    res = {
        "src": src, "cc": ver,
        "obj": os.path.relpath(out_obj, ROOT),
        "total": len(rows), "ok": len(ok), "bad": len(bad),
        "bytes_ok": sum(r["size"] for r in ok),
        "bytes_total": sum(r["size"] for r in rows),
        "rows": [{k: (v.hex() if k == "body" else v) for k, v in r.items()}
                 for r in rows],
        "block": block,
    }
    if verbose:
        print(f"== {src} [{ver}] : {len(ok)}/{len(rows)} functions, "
              f"{res['bytes_ok']}/{res['bytes_total']} bytes")
        if block.get("ok"):
            print(f"   BLOCK MATCH 0x{block['start']:08X}..0x{block['end']:08X} "
                  f"({block['size']} B)")
        elif block:
            print(f"   block mismatch at 0x{block.get('start', 0):08X}: "
                  f"{block.get('why')}")
        for r in rows:
            mark = "OK " if r["ok"] else "BAD"
            a = ",".join(f"0x{x:08X}" for x in r["addrs"]) or "-"
            print(f"   {mark} {r['name']:<32} {r['size']:#6x} {r['kind'] or '':6} "
                  f"ncand={r['ncand']} {a}")
    return res


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--src")
    ap.add_argument("--cc", default="GC/1.2.5n")
    ap.add_argument("--sweep", nargs="*", default=None)
    ap.add_argument("--flags", default=DEFAULT_FLAGS)
    ap.add_argument("--include", action="append", default=None)
    ap.add_argument("--index", action="store_true")
    ap.add_argument("--json", default=None)
    ap.add_argument("--out", default=None, help="object output directory")
    ap.add_argument("--quiet", action="store_true")
    args = ap.parse_args()

    if args.index:
        build_index("dol")
        return 0
    if not args.src:
        ap.error("--src is required (or --index)")
    includes = args.include if args.include is not None else \
        [os.path.join(ROOT, "include/sdk"), os.path.join(ROOT, "include/sdk/msl")]
    idx = load_index(DOL_IDX)
    vers = args.sweep if args.sweep else [args.cc]
    results = []
    for ver in vers:
        results.append(verify(args.src, ver, args.flags, includes, idx,
                              out_dir=args.out, verbose=not args.quiet))
    if args.json:
        with open(args.json, "w") as f:
            json.dump(results, f, indent=1)
    if args.sweep:
        print("\n-- sweep summary --")
        for r in results:
            if "error" in r:
                print(f"   {r['cc']:<12} COMPILE ERROR")
            else:
                print(f"   {r['cc']:<12} {r['ok']}/{r['total']} funcs "
                      f"{r['bytes_ok']}/{r['bytes_total']} B")
    r = results[-1]
    if "error" in r:
        print(f"COMPILE ERROR [{r['cc']}] {r['src']}")
        print(r["error"])
        return 2
    return 0 if r["bad"] == 0 else 2


if __name__ == "__main__":
    sys.exit(main())
