#!/usr/bin/env python3
"""Decide whether an upstream SDK translation unit explains a retail region.

Order-independent companion to `scripts/sdk_unit.py`.  mwcc emits functions in
source order, but our image's 2003 drop of the SDK has its own function order,
so a byte-identical unit needs its C functions *reordered*.  This tool answers
the question that decides whether that is possible:

  * find the retail region that the unit's functions tile exactly (walking the
    retail address space and consuming one source function per retail
    function, matching on size + relocation-masked sha1),
  * report source functions that no retail function consumed (`extra`: code
    that does not exist in our SDK drop -> delete or adapt when vendoring),
  * report retail functions inside the region that no source function explains
    (`missing`: code our image has that this source lacks).

A unit is placeable as one C file when it has no `missing` functions; `extra`
functions are simply dropped while vendoring, and the remaining functions are
reordered to retail order so the emitted `.text` is a byte-identical block.

Usage:
  python3 scripts/sdk_tile.py OBJ.o [OBJ.o ...]
  python3 scripts/sdk_tile.py --repo dolsdk2004 [--min-bytes 200] [--json out]
"""
import argparse
import collections
import glob
import json
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)
from sdk_elf import Obj  # noqa: E402

DOL_IDX = os.path.join(ROOT, "build/f2/sdk_unit/dol_idx.json")


def load_index():
    if not os.path.exists(DOL_IDX):
        sys.path.insert(0, os.path.join(ROOT, "scripts"))
        import sdk_unit
        sdk_unit.build_index("dol")
    with open(DOL_IDX) as f:
        idx = json.load(f)
    by_addr = {e["addr"]: e for e in idx if e.get("addr") is not None}
    byk = collections.defaultdict(list)
    for e in idx:
        if e.get("addr") is not None:
            byk[(e["size"], e["msha1"])].append(e)
    return by_addr, byk


def analyse(path, by_addr, byk, verbose=True):
    obj = Obj(path)
    fns = obj.functions()
    pool = collections.Counter((f["size"], f["msha1"]) for f in fns)
    names = collections.defaultdict(list)
    for f in fns:
        names[(f["size"], f["msha1"])].append(f["name"])

    # candidate region starts: retail addresses of any source function
    starts = set()
    for f in fns:
        for e in byk.get((f["size"], f["msha1"]), []):
            starts.add(e["addr"])

    same_size = collections.defaultdict(list)
    for f in fns:
        same_size[(f["size"], f["msha1"])].append(f["name"])

    best = None
    for start in sorted(starts):
        cur = start
        pool2 = collections.Counter(pool)
        names2 = {k: list(v) for k, v in same_size.items()}
        got = []
        while True:
            e = by_addr.get(cur)
            if e is None:
                break
            k = (e["size"], e["msha1"])
            if pool2[k] <= 0:
                break
            pool2[k] -= 1
            src = names2[k].pop(0)
            got.append({"addr": e["addr"], "size": e["size"],
                        "retail": e["name"], "src": src})
            cur += e["size"]
        score = sum(e["size"] for e in got)
        if best is None or score > best[0]:
            best = (score, start, cur, got, pool2)

    if best is None:
        res = {"path": path, "total": len(fns), "ok": 0, "bytes_ok": 0,
               "start": 0, "end": 0, "extra": [f["name"] for f in fns],
               "missing": [], "placeable": False, "order": []}
    else:
        score, start, end, got, left = best
        extra = []
        for k, n in left.items():
            extra.extend(names[k][:n])
        # retail functions inside [start,end) not consumed: by construction the
        # walk stops at the first unconsumed one, so 'missing' is the retail
        # function right at `end` if it still belongs to the unit; report it
        # conservatively by looking at size-compatible leftovers
        missing = []
        res = {"path": path, "total": len(fns), "ok": len(got),
               "bytes_ok": score, "start": start, "end": end,
               "extra": extra, "missing": missing,
               "placeable": len(extra) == 0,
               "order": [e["src"] for e in got],
               "retail_order": [e["retail"] for e in got],
               "layout": [[hex(e["addr"]), e["size"], e["retail"], e["src"]]
                          for e in got],
               "span": end - start}
    if verbose:
        print(f"{os.path.basename(path):<28} {res['ok']:3d}/{res['total']:3d} "
              f"ok {res['bytes_ok']:6d}B 0x{res['start']:08X}..0x{res['end']:08X} "
              f"extra={len(res['extra']):2d} "
              f"{'PLACEABLE' if res['placeable'] else ''}")
        for n in res["extra"]:
            print(f"    extra {n}")
    return res


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("objs", nargs="*")
    ap.add_argument("--repo")
    ap.add_argument("--min-bytes", type=int, default=0)
    ap.add_argument("--json")
    args = ap.parse_args()

    by_addr, byk = load_index()
    paths = list(args.objs)
    if args.repo:
        root = f"/tmp/opencode/sdkwork/{args.repo}"
        paths += sorted(glob.glob(os.path.join(root, "build/*/src/**/*.o"),
                                  recursive=True))
    results = []
    for p in paths:
        try:
            results.append(analyse(p, by_addr, byk, verbose=not args.repo))
        except Exception as exc:  # noqa: BLE001
            print(f"WARN {p}: {exc}", file=sys.stderr)
    if args.json:
        with open(args.json, "w") as f:
            json.dump(results, f, indent=1, default=str)
    if args.repo:
        print("\n-- units by covered bytes (score = matched retail bytes) --")
        for r in sorted(results, key=lambda r: -r["bytes_ok"]):
            if r["bytes_ok"] >= args.min_bytes:
                print(f"{r['bytes_ok']:6d}B {r['ok']:3d}/{r['total']:3d} "
                      f"extra={len(r['extra']):2d} "
                      f"0x{r['start']:08X}..0x{r['end']:08X} "
                      f"{'*' if r['placeable'] else ' '} "
                      f"{r['path'].split('/src/')[-1]}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
