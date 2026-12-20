"""Symbol, unit, subsystem and decomp-state tables for the census.

Everything here is read from the repository's own config files:

* ``config/GCNE7D/symbols.txt``     - DOL symbols, absolute addresses
* ``config/GCNE7D/symbols_rel.txt`` - REL symbols, section-relative
* ``config/GCNE7D/splits*.txt``     - unit ownership of address ranges
* ``configure.py``                 - matching / equivalent / not decompiled
* ``config/GCNE7D/twins.txt``      - twin units configure.py registers as
                                     matching (via a comprehension, so they
                                     never appear as literal Object(...) calls)
* ``docs/SUBSYSTEMS.md``           - REL .text ranges by subsystem
"""

import bisect
import re
import struct
from dataclasses import dataclass, field
from pathlib import Path

DOL = "dol"
REL = "rel"

# Section order of a game REL (REL v3): the first sections are reserved and
# the file data sections follow.  main.rel has exactly these six populated,
# starting at section index 3.
REL_SECTIONS = [".text", ".ctors", ".dtors", ".rodata", ".data", ".bss"]


@dataclass
class Func:
    addr: int
    size: int
    name: str
    module: str

    @property
    def end(self):
        return self.addr + self.size


@dataclass
class UnitRange:
    unit: str
    module: str
    start: int
    end: int


@dataclass
class Subsystem:
    name: str
    start: int  # REL .text relative
    end: int


def read_rel_header(rel_path):
    """Yield (section name, file offset, size) for a REL's data sections."""
    with open(rel_path, "rb") as f:
        (module_id, _next, _prev, num_sections, sec_info_off,
         _name_off, _name_size, version) = struct.unpack(">8I", f.read(32))
        f.seek(sec_info_off)
        info = [struct.unpack(">2I", f.read(8)) for _ in range(num_sections)]
    if version != 3:
        raise SystemExit("unexpected REL version %d" % version)
    if module_id != 1:
        raise SystemExit("unexpected REL module id %d" % module_id)
    for i, name in enumerate(REL_SECTIONS):
        idx = 3 + i
        if idx >= len(info):
            break
        yield name, info[idx][0] & ~1, info[idx][1]  # bit 0 = executable


_SYM_RE = re.compile(
    r"^(\S+)\s*=\s*([.\w]+):0x([0-9A-Fa-f]+);\s*(?://\s*(.*))?$")
_TYPE_RE = re.compile(r"type:(\w+)")
_SIZE_RE = re.compile(r"size:0x([0-9a-fA-F]+)")


def parse_symbols(path, module, section_base=None):
    """Parse a dtk symbols file into a list of Func (functions only)."""
    funcs = []
    for line in Path(path).read_text(errors="replace").splitlines():
        m = _SYM_RE.match(line.strip())
        if not m:
            continue
        name, section, addr_s, comment = m.groups()
        comment = comment or ""
        tm = _TYPE_RE.search(comment)
        if tm and tm.group(1) != "function":
            continue
        base = 0 if section_base is None else section_base.get(section)
        if base is None:
            continue
        size = 0
        sm = _SIZE_RE.search(comment)
        if sm:
            size = int(sm.group(1), 16)
        funcs.append(Func(base + int(addr_s, 16), size, name, module))
    return funcs


def parse_splits(path, module, text_offset=0):
    """Unit .text ranges from a splits file, as absolute addresses."""
    ranges = []
    unit = None
    for line in Path(path).read_text(errors="replace").splitlines():
        if not line.strip() or line.strip() == "Sections:":
            continue
        if not line[0].isspace():
            unit = line.strip().rstrip(":")
            continue
        m = re.match(r"\s*\.text\s+start:0x([0-9a-fA-F]+)\s+end:0x([0-9a-fA-F]+)",
                     line)
        if m and unit:
            ranges.append(UnitRange(unit, module,
                                    text_offset + int(m.group(1), 16),
                                    text_offset + int(m.group(2), 16)))
    return ranges


_OBJ_RE = re.compile(r'Object\(\s*(Matching|NonMatching)\s*,\s*"([^"]+)"')
_EQ_RE = re.compile(r'Equivalent\(\s*"([^"]+)"')
_MF_RE = re.compile(r'MatchingFor\([^)]*\)\s*,\s*"([^"]+)"')
_STATE_ORDER = ["not-decompiled", "matching-for", "equivalent", "matched"]


def parse_decomp_states(configure_py, twins_txt=None):
    """unit -> 'matched' | 'equivalent' | 'matching-for' | 'not-decompiled'."""
    states = {}

    def put(unit, state):
        old = states.get(unit)
        if old is None or _STATE_ORDER.index(state) > _STATE_ORDER.index(old):
            states[unit] = state

    for line in Path(configure_py).read_text(errors="replace").splitlines():
        for m in _OBJ_RE.finditer(line):
            put(m.group(2), "matched" if m.group(1) == "Matching" else "not-decompiled")
        for m in _EQ_RE.finditer(line):
            put(m.group(1), "equivalent")
        for m in _MF_RE.finditer(line):
            put(m.group(1), "matching-for")
    if twins_txt is not None and Path(twins_txt).is_file():
        # Twin units are registered in configure.py by comprehension over
        # twins.txt, so the regexes above never see them; without this they
        # all look not-decompiled and the work queue re-dispatches them.
        # Manifest keys mirror tools/find_twins.py: DOL units carry their
        # path (main/twins/t_...), REL units are bare stems (t_...).
        for line in Path(twins_txt).read_text(errors="replace").splitlines():
            if not line.strip() or line.startswith("#") or line[0].isspace():
                continue
            stem = line.strip()
            if "/" not in stem:
                stem = f"rel/twins/{stem}"
            put(f"{stem}.cpp", "matched")
    return states


_RANGE_RE = re.compile(r"`([0-9A-Fa-f]+)`\s*-\s*`([0-9A-Fa-f]+)`")


def parse_subsystems(path):
    """REL .text subsystem ranges out of docs/SUBSYSTEMS.md."""
    out = []
    for line in Path(path).read_text(errors="replace").splitlines():
        if not line.startswith("|"):
            continue
        cells = [c.strip() for c in line.strip().strip("|").split("|")]
        if len(cells) < 5:
            continue
        m = _RANGE_RE.search(cells[0])
        if not m:
            continue
        out.append(Subsystem(cells[4].strip("`"), int(m.group(1), 16),
                             int(m.group(2), 16)))
    # Several rows share a name ("Unidentified"): keep them apart.
    names = [s.name for s in out]
    for s in out:
        if names.count(s.name) > 1:
            s.name = "%s (%06X)" % (s.name, s.start)
    return out


class AddressSpace:
    """Resolve guest PCs to functions, units and subsystems."""

    def __init__(self, repo):
        repo = Path(repo)
        self.repo = repo
        cfg = repo / "config" / "GCNE7D"
        self.rel_sections = {name: off for name, off, _size in
                             read_rel_header(repo / "orig" / "GCNE7D" / "sys" / "main.rel")}
        self.rel_base = 0

        self.dol_funcs = parse_symbols(cfg / "symbols.txt", DOL)
        self.rel_funcs = parse_symbols(cfg / "symbols_rel.txt", REL,
                                       section_base=self.rel_sections)
        self.dol_units = parse_splits(cfg / "splits.txt", DOL)
        self.rel_units = parse_splits(cfg / "splits_rel.txt", REL,
                                      text_offset=self.rel_sections.get(".text", 0))

        self.states = parse_decomp_states(repo / "configure.py",
                                          repo / "config" / "GCNE7D" / "twins.txt")
        self.subsystems = parse_subsystems(repo / "docs" / "SUBSYSTEMS.md")
        self._resort()

    def _resort(self):
        self.funcs = sorted(self.dol_funcs + self.rel_funcs, key=lambda f: f.addr)
        self.units = sorted(self.dol_units + self.rel_units, key=lambda u: u.start)
        self._unit_starts = [u.start for u in self.units]

    def set_rel_base(self, base):
        """Apply the runtime REL load address discovered through OSLink."""
        if self.rel_base == base:
            return
        if self.rel_base:
            raise RuntimeError("REL base already set to %#x" % self.rel_base)
        self.rel_base = base
        for f in self.rel_funcs:
            f.addr += base
        for u in self.rel_units:
            u.start += base
            u.end += base
        self._resort()

    @property
    def rel_text_start(self):
        return self.rel_base + self.rel_sections.get(".text", 0)

    # -- lookups -------------------------------------------------------
    def function_at(self, pc):
        lo, hi = 0, len(self.funcs)
        while lo < hi:
            mid = (lo + hi) // 2
            if self.funcs[mid].addr <= pc:
                lo = mid + 1
            else:
                hi = mid
        if lo == 0:
            return None
        f = self.funcs[lo - 1]
        if f.size:
            return f if pc < f.end else None
        # No size: the symbol owns up to the next symbol.
        nxt = self.funcs[lo].addr if lo < len(self.funcs) else f.addr + 0x1000
        return f if pc < nxt else None

    def unit_at(self, pc):
        i = bisect.bisect_right(self._unit_starts, pc) - 1
        # Unit ranges do not overlap; look back a little for safety.
        for u in self.units[max(0, i - 2):i + 1][::-1]:
            if u.start <= pc < u.end:
                return u.unit
        return None

    def dol_symbol(self, name):
        for f in self.dol_funcs:
            if f.name == name:
                return f.addr
        return None

    def decomp_state(self, unit):
        if not unit:
            return "not-split"  # DOL code not in any unit yet
        return self.states.get(unit, "not-decompiled")

    def subsystem_at(self, pc):
        """Subsystem name for an address in the REL .text."""
        if not self.rel_base or pc < self.rel_text_start:
            return None
        off = pc - self.rel_text_start
        for s in self.subsystems:
            if s.start <= off < s.end:
                return s.name
        return None
