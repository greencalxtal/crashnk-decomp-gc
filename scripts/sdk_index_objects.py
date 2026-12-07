#!/usr/bin/env python3
"""Index ELF objects into per-function, relocation-masked code fingerprints.

For every STT_FUNC symbol with st_size > 0 defined in an executable PROGBITS
section we take the raw section bytes of the function, zero out the 4 bytes at
every matching .rela.<section> relocation offset that falls inside the
function, and store a sha1 of the result.  This makes code comparison
independent of relocation targets, which differ between an unlinked SDK object
(placeholders) and dtk's objects split out of a linked DOL (resolved and
re-emitted as relocations).

Usage:
  python3 scripts/sdk_index_objects.py --out idx.json [--symbols FILE] \
      [obj.o ... | --glob 'pattern' ...]

Absolute addresses on our side come from the object file name
(auto_<addr>_<section>.o, auto_fn_<addr>_text.o, ...), falling back to a
name -> address lookup in a dtk symbols file.  REL-side objects use offsets
(fn_1_<off> style names, addr = st_value).
"""
import glob
import hashlib
import json
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from sdk_elf import Obj  # noqa: E402

RE_ADDR_NAME = re.compile(r"fn(?:_\d+)?_([0-9A-Fa-f]{1,8})$")


def load_symbols(path):
    """Parse a dtk symbols file: name = .text:0xADDR; type:function size:0xN"""
    table = {}
    with open(path) as f:
        for line in f:
            m = re.match(r"(\S+) = \.(\w+):0x([0-9A-Fa-f]+);", line)
            if not m:
                continue
            name, sec, addr = m.group(1), m.group(2), int(m.group(3), 16)
            if "type:function" in line and sec in ("text", "init"):
                table[name] = addr
    return table


def load_functions(path):
    obj = Obj(path)
    if obj.by_name.get(".symtab") is None:
        return []
    # fix .rela.<sec> entries that reference data sections too (only offsets
    # inside exec sections matter)
    out = []
    for fn in obj.functions():
        out.append(fn)
    return out


def object_base(path, section):
    """Absolute address of a section's start for our extracted objects.

    Objects are named `auto_<addr>_<section>.o` (e.g. `auto_03_8007B5F8_text.o`),
    i.e. the section name is spelled without its leading dot.
    """
    name = os.path.basename(path)
    m = re.search(r"([0-9A-Fa-f]{8})_%s\.o$" % re.escape(section.lstrip(".")),
                  name)
    if m:
        return int(m.group(1), 16)
    return None


def main():
    args = sys.argv[1:]
    out = None
    symbols_file = None
    objs = []
    i = 0
    while i < len(args):
        if args[i] == "--out":
            out = args[i + 1]; i += 2
        elif args[i] == "--symbols":
            symbols_file = args[i + 1]; i += 2
        elif args[i] == "--glob":
            objs.extend(sorted(glob.glob(args[i + 1], recursive=True))); i += 2
        else:
            objs.append(args[i]); i += 1

    table = load_symbols(symbols_file) if symbols_file else {}

    entries = []
    unresolved = 0
    for path in objs:
        try:
            fns = load_functions(path)
        except Exception as exc:  # noqa: BLE001
            print(f"WARN: {path}: {exc}", file=sys.stderr)
            continue
        for fn in fns:
            base = object_base(path, fn["sec"])
            # the object file name gives the section's start address, so the
            # function address is base + section offset
            addr = None if base is None else base + fn["off"]
            if addr is None:
                addr = table.get(fn["name"])
            if addr is None:
                m = RE_ADDR_NAME.match(fn["name"])
                if m:
                    val = int(m.group(1), 16)
                    if val == fn["off"]:
                        addr = val          # REL-style offset name
                    elif len(m.group(1)) == 8:
                        addr = val          # DOL-style absolute name
            if addr is None:
                unresolved += 1
            fn["addr"] = addr
            fn["obj"] = path
            entries.append(fn)

    if out:
        with open(out, "w") as f:
            json.dump(entries, f, indent=1)
    total = sum(e["size"] for e in entries)
    print(f"{len(entries)} functions, {total} bytes "
          f"({unresolved} without absolute addr) -> {out or 'stdout'}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
