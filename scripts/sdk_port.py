#!/usr/bin/env python3
"""Port an upstream SDK source file into a byte-matching unit for our image.

Given a source file from a doldecomp repo, this tool:

  1. compiles it with the requested compiler + flags,
  2. recovers the retail `.text` region its functions tile (`sdk_tile`),
  3. for every source function that has no retail counterpart:
       * marks it `inline` if a matched function still calls it (our SDK drop
         inlined the helper and did not emit an out-of-line copy),
       * deletes its definition if nothing calls it (the function simply does
         not exist in our drop),
  4. repeats until the object reproduces the region as one contiguous block,
  5. writes the adapted source.

Usage:
  python3 scripts/sdk_port.py --src <upstream.c> --out src/sdk/<lib>/<File>.c \
      --cc GC/1.2.5n [--header hdr.txt]
"""
import argparse
import importlib.util
import os
import re
import shutil
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)


def load(name, path):
    spec = importlib.util.spec_from_file_location(name, path)
    mod = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(mod)
    return mod


unit = load("sdk_unit", os.path.join(HERE, "sdk_unit.py"))
tile = load("sdk_tile", os.path.join(HERE, "sdk_tile.py"))
reorder = load("sdk_reorder", os.path.join(HERE, "sdk_reorder.py"))
from sdk_elf import Obj  # noqa: E402

SDK_FLAGS = ("-O4,p -inline auto -enum int -fp hardware -Cpp_exceptions off "
             "-nodefaults -proc gekko -align powerpc -RTTI off "
             "-fp_contract off -fp fmadd -str reuse -char signed -common off "
             "-use_lmw_stmw on -nosyspath")
INCLUDES = [os.path.join(ROOT, "include/sdk"),
            os.path.join(ROOT, "include/sdk/msl")]


def compile_obj(src, cc, work):
    out = os.path.join(work, os.path.basename(src)[:-2] + ".o")
    p, out = unit.compile_unit(src, cc, SDK_FLAGS, out, INCLUDES)
    if p.returncode != 0:
        raise SystemExit("compile failed:\n" + (p.stderr or p.stdout)[-3000:])
    return out


def referenced_names(obj):
    names = set()
    for sec in obj.reloc_detail:
        for r in obj.relocs_with_symbols(sec):
            names.add(r["sym_name"])
    return names


def make_inline(text, name):
    lines = text.split("\n")
    _ls, blocks, _used = reorder.split_source(text)
    out = list(lines)
    hit = False
    for s, e, n in blocks:
        if n != name:
            continue
        # the header line is the first line of the block that is not a comment
        for k in range(s, e + 1):
            ln = out[k]
            if re.match(r"^\s*(static\s+)?[\w\*]" , ln) and name + "(" in ln:
                ln2 = re.sub(r"^(\s*)(static\s+)?(inline\s+)?", r"\1inline ",
                             ln)
                out[k] = ln2
                hit = True
                break
        break
    if not hit:
        # fall back: replace the storage class on the definition line
        out = [re.sub(r"^(\s*)(static\s+)?(inline\s+)?" + name + r"\b",
                      r"\1inline " + name, ln) if name in ln and "(" in ln else ln
               for ln in out]
    text = "\n".join(out)
    # prototypes of the same name become inline declarations too
    text = re.sub(r"^(\s*)static\s+([\w\s\*]+?)\b" + name + r"\s*\(",
                  lambda m: f"{m.group(1)}inline {m.group(2).strip()} {name}(",
                  text, flags=re.M)
    return text


def remove_function(text, name):
    lines = text.split("\n")
    _ls, blocks, _used = reorder.split_source(text)
    keep = [True] * len(lines)
    for s, e, n in blocks:
        if n == name:
            for k in range(s, e + 1):
                keep[k] = False
    text = "\n".join(l for k, l in enumerate(lines) if keep[k])
    # drop leftover prototypes
    text = re.sub(r"^[ \t]*(static\s+)?[\w\s\*]+?\b" + name +
                  r"\s*\([^;{]*\)\s*;\s*$", "", text, flags=re.M)
    return text


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--src", required=True)
    ap.add_argument("--out", required=True)
    ap.add_argument("--cc", default="GC/1.2.5n")
    ap.add_argument("--header", default=None)
    ap.add_argument("--max-iter", type=int, default=8)
    args = ap.parse_args()

    work = os.path.join(ROOT, "build/f2/sdk_unit/port")
    os.makedirs(work, exist_ok=True)
    cur_src = os.path.join(work, os.path.basename(args.src))
    shutil.copyfile(args.src, cur_src)
    text = open(cur_src).read()

    by_addr, byk = tile.load_index()
    for it in range(args.max_iter):
        obj_path = compile_obj(cur_src, args.cc, work)
        obj = Obj(obj_path)
        result = tile.analyse(obj_path, by_addr, byk, verbose=False)
        extras = result["extra"]
        print(f"iter {it}: {result['ok']} funcs, {result['bytes_ok']} B, "
              f"0x{result['start']:08X}..0x{result['end']:08X}, "
              f"{len(extras)} extras")
        if not extras:
            break
        refs = referenced_names(obj)
        changed = []
        for name in extras:
            if name in refs:
                text = make_inline(text, name)
                changed.append(f"inline {name}")
            else:
                text = remove_function(text, name)
                changed.append(f"drop {name}")
        print("   " + ", ".join(changed))
        open(cur_src, "w").write(text)
    else:
        print("did not converge")
        return 2

    out_dir = os.path.join(work, "final")
    os.makedirs(out_dir, exist_ok=True)
    idx = unit.load_index(unit.DOL_IDX)
    res = unit.verify(cur_src, args.cc, SDK_FLAGS, INCLUDES, idx,
                      out_dir=out_dir, verbose=False)
    print(f"final: {res.get('ok')}/{res.get('total')} funcs, "
          f"block {res.get('block')}")
    body = open(cur_src).read()
    if args.header:
        body = open(args.header).read() + body
    open(os.path.join(ROOT, args.out), "w").write(body)
    print(f"wrote {args.out}")
    return 0 if res.get("block", {}).get("ok") else 2


if __name__ == "__main__":
    sys.exit(main())
