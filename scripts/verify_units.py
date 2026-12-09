#!/usr/bin/env python3
"""Coordinator-side verification of adopted units (C object vs dtk target).

For every unit carved in splits.txt (runtime/Runtime/, runtime/MSL_C/,
sdk/ or rel/), compare the object ninja built from our source
(build/GCNE7D/src/<unit>.o) against the dtk target object derived from the
retail binary (build/GCNE7D/obj/<unit>.o for the DOL,
build/GCNE7D/main_rel/obj/<unit>.o for the REL).

Comparison is per section, word-masked where EITHER side has a relocation
(same semantics as objdiff): a word with a reloc is only compared on its
non-relocated bits.

Prints MATCH / MISMATCH / EQUIVALENT per unit with the first offending section and a
byte-diff count, and writes the verdicts to build/f2/unit_verdicts.json.

Usage: python3 scripts/verify_units.py [--only sdk|rel|msl|runtime]
"""
import argparse
import json
import re
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent


class Elf:
    def __init__(self, path: Path):
        d = path.read_bytes()
        self.d = d
        end = ">" if d[5] == 2 else "<"
        e_shoff, = struct.unpack(end + "I", d[0x20:0x24])
        e_shentsize, e_shnum, e_shstrndx = struct.unpack(end + "HHH", d[0x2E:0x34])
        self.end = end
        sh = [struct.unpack(end + "10I", d[e_shoff + i * e_shentsize:e_shoff + (i + 1) * e_shentsize]) for i in range(e_shnum)]
        strtab = sh[e_shstrndx]
        names = d[strtab[4]:strtab[4] + strtab[5]]
        self.secs = {}
        self.relas = {}
        for s in sh:
            nm = names[s[0]:names.find(b"\0", s[0])].decode()
            if not nm:
                continue
            if nm.startswith(".rela."):
                ents = {}
                for i in range(s[5] // 12):
                    o, info, add = struct.unpack(end + "III", d[s[4] + i * 12:s[4] + (i + 1) * 12])
                    ents[o] = info & 0xFF
                self.relas[nm[5:]] = ents  # ".rela.text" -> ".text"
            elif s[1] != 8:  # not NOBITS
                self.secs[nm] = d[s[4]:s[4] + s[5]]

    def symtab_names(self):
        """Names of all defined symbols in .symtab."""
        d, end = self.d, self.end
        e_shoff, = struct.unpack(end + "I", d[0x20:0x24])
        e_shentsize, e_shnum, e_shstrndx = struct.unpack(end + "HHH", d[0x2E:0x34])
        sh = [struct.unpack(end + "10I", d[e_shoff + i * e_shentsize:e_shoff + (i + 1) * e_shentsize]) for i in range(e_shnum)]
        symtab = next((s for s in sh if s[1] == 2), None)
        if symtab is None:
            return []
        strtab = sh[symtab[6]]
        names = d[strtab[4]:strtab[4] + strtab[5]]
        out = []
        for i in range(symtab[5] // 16):
            st_name, st_value, st_size, st_info, st_other, st_shndx = struct.unpack(
                end + "IIIBBH", d[symtab[4] + i * 16:symtab[4] + (i + 1) * 16])
            nm = names[st_name:names.find(b"\0", st_name)].decode()
            if nm and st_shndx != 0:
                out.append(nm)
        return out




TYPE_MASK = {
    0: 0x00000000,   # NONE
    1: 0x00000000,   # ADDR32
    2: 0x03FFFFFC,   # ADDR24 -> keep opcode: mask = ~0x03FFFFFC
    3: 0x0000FFFF,   # ADDR16
    4: 0x0000FFFF,   # ADDR16_LO
    5: 0x0000FFFF,   # ADDR16_HI
    6: 0x0000FFFF,   # ADDR16_HA
    7: 0x00003FFF,   # ADDR14
    10: 0x03FFFFFC,  # REL24
    11: 0x0000FFFF,  # EMB_SDA21
    13: 0x0000FFFF,  # EMB_SDA21 (variant)
    14: 0x0000FFFF,  # REL14
    15: 0x0000FFFF,  # EMB_SDA21
    109: 0x00000000, # EMB_REL24
}


def word_mask(typ):
    """Bits of the containing word that are relocation-controlled."""
    if typ == 1 or typ == 109:
        return 0xFFFFFFFF
    if typ in (2, 10, 11):
        return 0x03FFFFFC
    if typ in (3, 4, 5, 6, 7, 14, 13, 15):
        return 0x0000FFFF
    return 0xFFFFFFFF


def masks_for(elf: Elf, sect: str):
    out = {}
    for off, typ in elf.relas.get(sect, {}).items():
        wi = off // 4
        out[wi] = out.get(wi, 0) | word_mask(typ)
    return out


def compare(base: Elf, target: Elf, sections):
    bad = []
    for sect in sections:
        a = base.secs.get(sect)
        b = target.secs.get(sect)
        if a is None and b is None:
            continue
        if a is None or b is None:
            bad.append((sect, f"missing in {'base' if a is None else 'target'}"))
            continue
        # the retail carve may end in zero alignment padding that mwcc leaves out
        pad = len(b) - len(a)
        if sect != ".text" and 0 < pad < 8 and not any(b[len(a):]):
            a += bytes(pad)
        if len(a) != len(b):
            bad.append((sect, f"size {len(a):#x} != {len(b):#x}"))
            continue
        ma, mb = masks_for(base, sect), masks_for(target, sect)
        ndiff = 0
        if a[len(a) & ~3:] != b[len(b) & ~3:]:
            ndiff += 1
        for i in range(len(a) // 4):
            m = ~(ma.get(i, 0) | mb.get(i, 0)) & 0xFFFFFFFF
            wa = struct.unpack_from(">I", a, i * 4)[0]
            wb = struct.unpack_from(">I", b, i * 4)[0]
            if (wa & m) != (wb & m):
                ndiff += 1
        if ndiff:
            bad.append((sect, f"{ndiff} word(s)"))
    return bad


def carved_units():
    units, cur = [], None
    for line in (ROOT / "config/GCNE7D/splits.txt").read_text().splitlines():
        m = re.match(r"^(\S+):$", line)
        if m and m.group(1) == "Sections":  # splits header, not a unit
            cur = None
            continue
        if m:
            cur = {"name": m.group(1), "sections": []}
            units.append(cur)
            continue
        if cur is not None:
            m2 = re.match(r"\t\.(\w+)\s+start:", line)
            if m2:
                cur["sections"].append("." + m2.group(1))
            elif line.strip() and not line.startswith("\t") and not line.startswith("#"):
                cur = None
    for line in (ROOT / "config/GCNE7D/splits_rel.txt").read_text().splitlines():
        m = re.match(r"^(\S+):$", line)
        if m and m.group(1) == "Sections":  # splits header, not a unit
            cur = None
            continue
        if m:
            cur = {"name": m.group(1), "sections": []}
            units.append(cur)
            continue
        if cur is not None:
            m2 = re.match(r"\t\.(\w+)\s+start:", line)
            if m2:
                cur["sections"].append("." + m2.group(1))
            elif line.strip() and not line.startswith("\t") and not line.startswith("#"):
                cur = None
    return units


def equivalent_units():
    """Units configure.py marks Equivalent(...): expected not to match."""
    text = (ROOT / "configure.py").read_text()
    return set(re.findall(r'^\s+Equivalent\("([^"]+)"', text, re.M))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--only", choices=["sdk", "rel", "msl", "runtime"])
    ap.add_argument("--json", type=Path, default=ROOT / "build/f2/unit_verdicts.json")
    args = ap.parse_args()

    equivalent = equivalent_units()
    verdicts = {}
    n_equivalent = 0
    for u in carved_units():
        name = u["name"]
        # carved but not reconstructed (tools/carve_rel.py): nothing to verify
        if name.startswith(("auto/", "rel_runtime/")):
            continue
        if args.only and not name.startswith({"sdk": "sdk/", "rel": "rel/", "msl": "runtime/MSL_C/", "runtime": "runtime/"}[args.only]):
            continue
        is_rel = name.startswith("rel/")
        src = ROOT / "build/GCNE7D/src" / (name.rsplit(".", 1)[0] + ".o")
        tgt = (ROOT / "build/GCNE7D/main_rel/obj" if is_rel else ROOT / "build/GCNE7D/obj") / (name.rsplit(".", 1)[0] + ".o")
        if not src.exists():
            verdicts[name] = ["no C object"]
            print(f"MISSING {name}")
            continue
        if not tgt.exists():
            verdicts[name] = ["no target object"]
            print(f"MISSING-TARGET {name} ({tgt})")
            continue
        bad = compare(Elf(src), Elf(tgt), u["sections"] or [".text"])
        verdicts[name] = [f"{s}: {w}" for s, w in bad]
        if name in equivalent:
            if bad:
                n_equivalent += 1
                del verdicts[name]
                print(f"EQUIVALENT {name}")
            else:
                print(f"MATCH    {name} (marked Equivalent: make it Matching)")
        elif bad:
            print(f"MISMATCH {name}: " + "; ".join(f"{s} {w}" for s, w in bad[:2]))
        else:
            print(f"MATCH    {name}")
    ok = sum(1 for v in verdicts.values() if not v)
    print(f"\nmatched {ok} / {len(verdicts)}, equivalent {n_equivalent}")
    args.json.parent.mkdir(parents=True, exist_ok=True)
    args.json.write_text(json.dumps(verdicts, indent=1))


if __name__ == "__main__":
    main()
