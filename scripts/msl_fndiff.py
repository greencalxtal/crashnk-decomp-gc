#!/usr/bin/env python3
"""Word-diff a compiled function against one retail DOL/REL function.

    python3 scripts/msl_fndiff.py <compiled.o> <func_name> <module> <retail_addr>

Prints the two disassemblies side by side (masked words shown as <rel>).
Relocation-masked words on either side are compared after masking.
"""

import struct
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import msl_transfer as mt  # noqa: E402


def get_func_by_name(obj: Path, name: str):
    for f in mt.extract_functions(obj):
        if f["name"] == name:
            return f
    raise SystemExit(f"function {name} not found in {obj}")


def get_retail(module: str, addr: int):
    import re
    rx = re.compile(r"auto_.*?_([0-9A-Fa-f]+)_(\w+)\.o$")
    dirs = {"dol": "build/GCNE7D/obj", "rel": "build/GCNE7D/main_rel/obj"}
    d = Path(dirs[module])
    for p in sorted(d.glob("auto_*.o")):
        m = rx.match(p.name)
        if not m:
            continue
        base = int(m.group(1), 16)
        elf = mt.Elf(p.read_bytes())
        s = elf.sec("." + m.group(2))
        if s is None or not (base <= addr < base + s["size"]):
            continue
        data = elf.sec_data(s)
        relas = elf.relas(elf.sections.index(s))
        off = addr - base
        size = 0
        # find symbol covering addr for size
        for sym in elf.symbols():
            if sym["type"] == 2 and sym["shndx"] == elf.sections.index(s) \
                    and sym["value"] <= off < sym["value"] + sym["size"] \
                    and sym["size"]:
                size = sym["size"]
                off = sym["value"]
                name = sym["name"]
                break
        if not size:
            continue
        b = data[off:off + size]
        masks = {w - off: mk for w, mk in relas.items() if off <= w < off + size}
        return dict(name=name, size=size, data=b, masks=masks)
    # named blobs (address not in filename): match by symbol address from
    # symbols.txt
    rsyms = {(a): (n, s, sec) for a, s, sec, n in mt.load_symbols(
        mt.ROOT / ("config/GCNE7D/" + ("symbols_rel.txt" if module == "rel"
                                     else "symbols.txt")))}
    want = rsyms.get(addr)
    if want is None:
        raise SystemExit(f"retail {module}:{addr:#x} not found")
    name, wantsize, _ = want
    for p in sorted(d.glob("auto_*.o")):
        if rx.match(p.name):
            continue
        elf = mt.Elf(p.read_bytes())
        for sname in (".text", ".init"):
            s = elf.sec(sname)
            if s is None or s["size"] == 0:
                continue
            idx = elf.sections.index(s)
            for sym in elf.symbols():
                if sym["type"] == 2 and sym["size"] and sym["shndx"] == idx \
                        and sym["name"] == name:
                    data = elf.sec_data(s)
                    relas = elf.relas(idx)
                    b = data[sym["value"]:sym["value"] + sym["size"]]
                    masks = {w - sym["value"]: mk
                             for w, mk in relas.items()
                             if sym["value"] <= w < sym["value"] + sym["size"]}
                    return dict(name=name, size=sym["size"], data=b,
                                masks=masks)
    raise SystemExit(f"retail {module}:{addr:#x} not found")


def words(data, masks, base=0):
    out = []
    for i in range(0, len(data), 4):
        (w,) = struct.unpack_from(">I", data, i)
        m = masks.get(i, 0xFFFFFFFF)
        out.append((base + i, w, m))
    return out


def dis(data, vma, tag="tmp"):
    tmp = Path("/tmp/opencode") / f"dis_{tag}.bin"
    tmp.write_bytes(data)
    p = subprocess.run([str(mt.ROOT / "build/tools/binutils/powerpc-eabi-objdump"),
                        "-D", "-b", "binary", "-m",
                        "powerpc:750cl", "--adjust-vma", hex(vma), "-EB",
                        str(tmp)], capture_output=True)
    return p.stdout.decode()


def main():
    obj, fname, module, addr = (Path(sys.argv[1]), sys.argv[2], sys.argv[3],
                                int(sys.argv[4], 16))
    cf = get_func_by_name(obj, fname)
    rf = get_retail(module, addr)
    cmasked = {o: w & m for o, w, m in words(cf["data"], cf["masks"])}
    rmasked = {o: w & m for o, w, m in words(rf["data"], rf["masks"])}
    n = max(len(cf["data"]), len(rf["data"])) // 4
    diffs = 0
    for i in range(n):
        a = cmasked.get(i * 4)
        b = rmasked.get(i * 4)
        if a != b:
            diffs += 1
            print(f"DIFF {i*4:#06x}: comp {a if a is None else hex(a)} "
                  f"retail {b if b is None else hex(b)}")
    print(f"total words {n}, differing {diffs} (sizes comp {cf['size']:#x} "
          f"retail {rf['size']:#x})")
    # side-by-side disasm of differing words
    va = 0x80000000
    cd = dis(cf["data"], va, "comp").splitlines()
    rd = dis(rf["data"], va, "retail").splitlines()
    for i in range(n):
        a = cmasked.get(i * 4)
        b = rmasked.get(i * 4)
        if a != b:
            for line in cd:
                if line.strip().startswith(f"{va + i*4:8x}"):
                    print("C:", line.strip())
            for line in rd:
                if line.strip().startswith(f"{va + i*4:8x}"):
                    print("R:", line.strip())
    # full disasm to files for eyeballing
    
    


if __name__ == "__main__":
    main()
