"""Function tables of a *built* main.dol / main.rel (not retail addresses).

With `--non-matching` the Equivalent objects change code sizes, so every
address after the first one moves.  The linked ELFs keep the symbol names,
and Equivalent units define every function of their carve under the retail
name, so a function's unit is found through its name in the retail tables
(tools/census/symbols.py) and its address through the built ELF.
"""

import re
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent / "census"))

from symbols import AddressSpace, Func, read_rel_header  # noqa: E402


def nm_functions(nm, elf):
    """(name, value, size) of every sized text symbol of an ELF."""
    out = subprocess.run([str(nm), "-S", "--defined-only", str(elf)],
                         capture_output=True, text=True, check=True).stdout
    funcs = []
    for line in out.splitlines():
        parts = line.split()
        if len(parts) != 4 or parts[2] not in ("t", "T", "W", "w"):
            continue
        value, size, _kind, name = parts
        size = int(size, 16)
        if size:
            funcs.append((name, int(value, 16), size))
    return funcs


class BuiltSpace:
    """Functions of one build, resolved like census' AddressSpace."""

    def __init__(self, repo, build_dir, equiv_retail=()):
        repo = Path(repo)
        build_dir = Path(build_dir)
        self.retail = AddressSpace(repo)
        nm = repo / "build" / "tools" / "binutils" / "powerpc-eabi-nm"
        self.dol_path = build_dir / "main.dol"
        self.rel_path = build_dir / "main_rel" / "main_rel.rel"
        self.rel_sections = {n: off for n, off, _s in read_rel_header(self.rel_path)}
        self.rel_base = 0

        # name -> retail unit
        unit_of = {}
        for f in self.retail.funcs:
            u = self.retail.unit_at(f.addr)
            if u:
                unit_of[(f.module, f.name)] = u
        self.unit_of_name = unit_of
        states = self.retail.states
        self.equiv_units = {u for u, s in states.items() if s == "equivalent"}
        # Units actually linked from our source in this build.
        self.ours = self.equiv_units - set(equiv_retail)

        self.dol_funcs = [Func(v, s, n, "dol")
                          for n, v, s in nm_functions(nm, build_dir / "main.elf")]
        rel_text = self.rel_sections.get(".text", 0)
        self.rel_funcs = [Func(rel_text + v, s, n, "rel")
                          for n, v, s in nm_functions(nm, build_dir / "main_rel" / "main_rel.plf")]
        self.dol_data = {}
        out = subprocess.run([str(nm), "--defined-only", str(build_dir / "main.elf")],
                             capture_output=True, text=True, check=True).stdout
        for line in out.splitlines():
            parts = line.split()
            if len(parts) == 3:
                self.dol_data[parts[2]] = int(parts[0], 16)
        self.by_name = {}
        for f in self.dol_funcs + self.rel_funcs:
            self.by_name.setdefault(f.name, f)
        self._resort()

    def _resort(self):
        self.funcs = sorted(self.dol_funcs + self.rel_funcs, key=lambda f: f.addr)
        self._starts = [f.addr for f in self.funcs]

    def set_rel_base(self, base):
        if self.rel_base == base:
            return
        if self.rel_base:
            raise RuntimeError("REL base already set to %#x" % self.rel_base)
        self.rel_base = base
        for f in self.rel_funcs:
            f.addr += base
        self._resort()

    @property
    def rel_text_start(self):
        return self.rel_base + self.rel_sections.get(".text", 0)

    def function_at(self, pc):
        import bisect
        i = bisect.bisect_right(self._starts, pc) - 1
        if i >= 0 and pc < self.funcs[i].end:
            return self.funcs[i]
        return None

    def unit_of(self, f):
        return self.unit_of_name.get((f.module, f.name)) if f else None

    def describe(self, pc):
        f = self.function_at(pc)
        if not f:
            return "%08x" % pc
        u = self.unit_of(f)
        tag = ""
        if u in self.ours:
            tag = " [ours]"
        return "%08x %s+0x%x (%s%s)" % (pc, f.name, pc - f.addr, u or "-", tag)

    def symbol(self, name):
        f = self.by_name.get(name)
        return f.addr if f else None

    def resolve(self, spec):
        """'rel:<.text offset>' (retail name fn_1_<OFF>), hex address or name."""
        if spec.startswith("rel:"):
            # Retail .text offset -> retail function -> its name here.
            want = self.retail.rel_text_start + int(spec[4:], 16)
            rf = next((f for f in self.retail.rel_funcs if f.addr == want), None)
            spec = rf.name if rf else "fn_1_%X" % int(spec[4:], 16)
        if re.fullmatch(r"(0x)?[0-9a-fA-F]{8}", spec):
            return int(spec, 16)
        return self.symbol(spec)

    def ours_funcs(self):
        return [f for f in self.dol_funcs + self.rel_funcs
                if self.unit_of(f) in self.ours]
