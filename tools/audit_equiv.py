#!/usr/bin/env python3
"""Audit Equivalent units against retail, because they are not runtime tested.

For every `Equivalent(...)` unit in configure.py this pairs the retail
disassembly (dtk asm) with the compiled object (already built in
build/GCNE7D/src/) and compares, per function:

  - the multiset of call targets,
  - the referenced data symbols,
  - load/store displacements off non-stack registers,
  - constants loaded into argument registers before a call,
  - argument registers per call site: one retail sets for the call (or an
    incoming parameter it leaves untouched for it, a hidden pass-through)
    where ours does not. These are leads: the scan is linear, so loops and
    branch merges give false positives (arg_reg_maybe most of all).

Instructions are aligned on their mnemonic first, so register allocation,
scheduling and loop unrolling (a repeated block on one side) do not count as
differences: only aligned instructions whose operands disagree, plus symbols
or calls that exist on one side only, are scored. The report is ranked, so the
top is worth reading by hand against the asm.

Known false positives are not scored: a call, symbol or vtable slot that only
ours has ("retail never, ours X") is usually retail's inlined copy of a
function our source calls (or an MSL name retail resolved to its alias), so
only the retail-only direction is reported; call names are compared by their
base name (`strstr__FPCcPCc` is `strstr`); immediates with a relocation are
not constants (`lis r4, sym@ha` + `addi r4, r4, @l` is not `0`); and a method
pointer computed with `addi rD, rS, k` counts as slot k, not slot 0.

    python3 tools/audit_equiv.py                 # ranked report, top 40
    python3 tools/audit_equiv.py --top 100
    python3 tools/audit_equiv.py --function fn_1_106E88 -v
    python3 tools/audit_equiv.py --unit equiv_twins --json build/audit.json
    python3 tools/audit_equiv.py --since HEAD~5  # only units changed since a commit

`--since <rev>` is the cheap pre-commit pass: it keeps only the units whose
source changed since <rev> (git diff, so merged and uncommitted edits both
count, plus untracked files), which is what a worker needs before committing
instead of re-auditing every Equivalent unit in the tree.

`--protos` is a separate pass for calls that lost an argument: C++ `f()` means
no parameters, so `fn_800590E4()` compiles while retail has the object in r3.
It compares each prototype in an Equivalent unit with the registers the callee
reads before writing them (`reads`; `gap` when it skips a lower register, which
is often an uninitialised read), then with its definition or the other
units' prototypes when an indirect call may read the rest (`forwards`); `-v`
adds the ones the callee ignores (`unused`).

    python3 tools/audit_equiv.py --protos --top 200
    python3 tools/audit_equiv.py --protos --unit rel_5950c

Run `python3 configure.py && ninja` first: the equivalent objects and the asm
must be current.
"""

import argparse
import ast
import json
import operator
import re
import subprocess
import sys
from collections import Counter
from difflib import SequenceMatcher
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
OBJDUMP = ROOT / "build/tools/binutils/powerpc-eabi-objdump"
ASM = ROOT / "build/GCNE7D/asm"
REL_ASM = ROOT / "build/GCNE7D/main_rel/asm"
OBJ = ROOT / "build/GCNE7D/src"
CONFIGURE = ROOT / "configure.py"

WEIGHTS = {
    "call_diff": 6,
    "symbol_diff": 6,
    "vtable_diff": 8,
    "access_diff": 8,
    "arg_reg_diff": 6,
    "arg_reg_maybe": 3,
    "arg_value_diff": 5,
    "disp_diff": 5,
    "li_diff": 3,
    "addi_diff": 2,
    "cmp_diff": 2,
    "mask_diff": 2,
    "const_arg_diff": 4,
    "call_missing": 4,
    "call_extra": 2,
    "data_missing": 4,
    "data_extra": 2,
    "disp_missing": 1,
    "disp_shift": 5,
    "result_ptr": 8,
    "param_unused": 6,
    "disp_extra": 1,
    "field_gap": 2,
}

REG = re.compile(r"^(?:[rf]|cr|vs|vr)\d+$")
IMM = re.compile(r"^-?(?:0x[0-9a-fA-F]+|\d+)$")
# the lookbehind keeps `lbl_802977A8@sda21(r0)` from reading as 0x15(r0)
MEM = re.compile(r"(?<![\w$.@])(-?(?:0x[0-9a-fA-F]+|\d+))\(r(\d+)\)")
SYM = re.compile(r"(?<![\w$.])[A-Za-z_.$][\w$.]*")
LABEL = re.compile(r"^\.L_[\w]+:$")
# condition-register operands are spelled differently by the two disassemblers
COND = re.compile(r"^(?:cr\d+)?(?:eq|ne|lt|gt|le|ge|so|un)$")
# special registers: not symbols
SPECIAL = re.compile(r"^(?:qr|fpscr|msr|ctr|lr|xer|mq|gqr|hid)\d*$")

LOADS = {
    "lwz", "lwzu", "lwzx", "lwzux", "lhz", "lhzu", "lhzx", "lha", "lhau",
    "lhax", "lbz", "lbzu", "lbzx", "lbzux", "lmw", "lfs", "lfsu", "lfsx",
    "lfd", "lfdu", "lfd", "lwarx", "lwbrx", "lhbrx", "lswi", "lswx",
    "psq_l", "psq_lx",
}
STORES = {
    "stw", "stwu", "stwx", "stwux", "sth", "sthu", "sthx", "stb", "stbu",
    "stbx", "stbux", "stmw", "stfs", "stfsu", "stfsx", "stfd", "stfdu",
    "stfdx", "stwcx.", "stwbrx", "sthbrx", "stswi", "stswx", "psq_st",
    "psq_stx",
}
CALLS = {"bl", "b", "bc", "bcl", "bctrl", "blrl", "bcctrl", "bclrl"}
# the compiler's register-save helpers follow the frame size: not a difference
IGNORE_CALL = re.compile(r"^_(?:save|rest)(?:gpr|fpr|vrsave)_\d+$")


def base_mnemonic(mnem):
    return mnem.rstrip(".").rstrip("+")


def align_mnemonic(mnem):
    """clrlwi/clrrwi are rlwinm aliases: a wrong mask can change the alias."""
    mnem = base_mnemonic(mnem)
    return "rlwinm" if mnem in ("clrlwi", "clrrwi") else mnem


class Insn:
    __slots__ = ("mnem", "ops", "sym", "call", "relocs", "eff", "vslot", "target")

    def __init__(self, mnem, ops):
        self.mnem = mnem
        self.ops = ops
        self.sym = None
        self.call = None
        self.relocs = []
        self.eff = None
        self.vslot = False
        self.target = False  # branch target: a value from the fall-through is not known here

    @property
    def token(self):
        mnem = base_mnemonic(self.mnem)
        m = MEM.search(self.ops)
        if m and mnem in LOADS | STORES:
            # memory accesses align on their displacement: an unrolled run is
            # left over instead of pairing with the loop's single load.
            return f"{mnem}:{int(m[1], 0):#x}"
        return align_mnemonic(mnem)

    def __repr__(self):
        return f"{self.mnem} {self.ops}"


def clean_symbol(s):
    s = s.split("@")[0]
    return s


def norm_call(s):
    """Base name of a call target: `strstr__FPCcPCc` -> `strstr`.

    Retail's symbol table has the unmangled MSL aliases while our object
    carries the mangled names of the same function, so the mangled suffix
    must not count as a different callee. `__dl__8igObjectFPv` keeps its
    operator prefix (`__dl`).
    """
    if not s:
        return s
    s = s.rsplit("::", 1)[-1]
    parts = s.split("__")
    if len(parts) > 1:
        return (parts[0] or "__" + parts[1])
    return s


def member_name(sym):
    """CodeWarrior member mangling to `Class::method`, else None.

    `readFile__9igIGBFileFv` -> `igIGBFile::readFile`,
    `get__Q23Gap4ListCFv` -> `Gap::List::get`."""
    m = re.match(r"(.+?)__(?:Q(\d))?(?=\d)", sym)
    if not m:
        return None
    method, rest, classes = m[1], sym[m.end():], []
    for _ in range(int(m[2] or 1)):
        n = re.match(r"\d+", rest)
        if not n:
            return None
        end = n.end() + int(n[0])
        classes.append(rest[n.end():end])
        rest = rest[end:]
    if not rest.startswith(("F", "CF")):
        return None
    method = {"__ct": classes[-1], "__dt": "~" + classes[-1]}.get(method, method)
    return "::".join(classes + [method])


def find_function(funcs, name):
    """funcs[name], or the mangled C++ function retail calls `name`.

    `name` is `Class::method` or a plain `method`; None when no or several
    object functions (overloads, classes) could be meant."""
    if name in funcs:
        return funcs[name]
    if "::" in name:
        hits = [s for s in funcs if member_name(s) == name]
    else:
        hits = [s for s in funcs if s.startswith(name + "__") and norm_call(s) == name]
    return funcs[hits[0]] if len(hits) == 1 else None


def operand_symbols(ops):
    out = []
    # `"@stringBase0"@ha` is a compiler-local literal (parse_obj drops ours
    # too); any other quoted name just loses its quotes and relocation suffix
    ops = re.sub(r'"([^"]*)"(?:@\w+)?',
                 lambda m: "" if m[1].startswith("@") else m[1], ops)
    for tok in re.findall(r"(?<![\w$.])[A-Za-z_.$](?:[\w$.]|::~?)*(?:@\w+)?", ops):
        name = clean_symbol(tok)
        if name.startswith(".L_"):
            continue
        if REG.match(name):
            continue
        if COND.match(name) or SPECIAL.match(name):
            continue
        if name in ("r", "f", "cr", "vs", "vr"):
            continue
        out.append(name)
    return out


def mark_asm_targets(at_label, refs):
    """Flag the instruction each branched-to `.L_` label names.

    Only labels a branch jumps to count: a jump-table entry is also a label,
    but our object shows no branch to it, so both sides must skip it."""
    for name in refs:
        if name in at_label:
            at_label[name].target = True


def parse_asm(path):
    funcs = {}
    cur = None
    pending = []   # labels waiting for the next instruction
    at_label = {}  # label -> the instruction after it, in this function
    refs = set()   # labels some branch in this function jumps to
    for line in path.read_text(errors="ignore").splitlines():
        if m := re.match(r"\.fn (\S+?)(?:,|$)", line):
            if cur is not None:
                mark_asm_targets(at_label, refs)
            cur = funcs.setdefault(m[1], [])
            pending, at_label, refs = [], {}, set()
            continue
        if line.startswith(".endfn"):
            if cur is not None:
                mark_asm_targets(at_label, refs)
            cur = None
            continue
        if cur is None:
            continue
        if LABEL.match(line.strip()):
            pending.append(line.strip()[:-1])
            continue
        m = re.match(r"\s*/\*[^*]*\*/\s*(.*)", line)
        if not m:
            continue
        text = m[1].strip()
        if not text or LABEL.match(text) or text.startswith("."):
            continue
        parts = text.split(None, 1)
        ins = Insn(parts[0], parts[1] if len(parts) > 1 else "")
        for name in pending:
            at_label[name] = ins
        pending = []
        if base_mnemonic(ins.mnem).startswith("b"):
            refs.update(re.findall(r"\.L_\w+", ins.ops))
        for s in operand_symbols(ins.ops):
            # a conditional branch out of the function (REL14) is a call too
            if (base_mnemonic(ins.mnem) in CALLS or base_mnemonic(ins.mnem).startswith("b")) and not ins.call:
                ins.call = s
            else:
                ins.sym = ins.sym or s
        cur.append(ins)
    if cur is not None:
        mark_asm_targets(at_label, refs)
    return funcs


def mark_obj_targets(insns, by_addr):
    """Flag the instructions a local branch jumps to (objdump has no labels).

    A branch with a relocation or a call target leaves the function, so it
    is skipped: its operand is not an address in this function."""
    for ins in insns:
        if ins.relocs or ins.call or not ins.mnem.startswith("b"):
            continue
        m = re.search(r"\b([0-9a-f]+) <", ins.ops)
        if m and (t := by_addr.get(int(m[1], 16))) is not None:
            t.target = True


def parse_obj(path):
    out = subprocess.run([str(OBJDUMP), "-dr", "-M", "gekko", str(path)],
                         capture_output=True, text=True).stdout
    funcs = {}
    cur = None
    by_addr = {}
    for line in out.splitlines():
        if m := re.match(r"^([0-9a-f]+) <(\S+)>:$", line):
            if cur is not None:
                mark_obj_targets(cur, by_addr)
            cur = funcs.setdefault(m[2], [])
            by_addr = {}
            continue
        if m := re.match(r"^\s*([0-9a-f]+):\t[0-9a-f ]+\t(\S+)\s*(.*)$", line):
            ins = Insn(m[2], m[3].strip())
            if cur is not None:
                cur.append(ins)
                by_addr[int(m[1], 16)] = ins
            continue
        if m := re.match(r"^\s*([0-9a-f]+): R_PPC_(\S+)\s+(\S+)", line):
            addr, rtype, sym = int(m[1], 16), m[2], clean_symbol(m[3])
            ins = by_addr.get(addr & ~3)
            if ins is None:
                continue
            ins.relocs.append((rtype, sym))
            if rtype.endswith("REL24") or rtype.endswith("REL14"):
                if not ins.call:
                    ins.call = sym
            elif not ins.sym:
                ins.sym = sym
    if cur is not None:
        mark_obj_targets(cur, by_addr)
    return funcs


_DATA_DIRECTIVES = None


def data_directives():
    """Symbol -> set of assembler directives of its data object.

    Scans the generated data dumps once: a symbol emitted only as `.float` /
    `.double` is a literal-pool constant, so a retail reference to it that our
    object does not repeat is pooling noise, not a missing datum."""
    global _DATA_DIRECTIVES
    if _DATA_DIRECTIVES is not None:
        return _DATA_DIRECTIVES
    m = {}
    for root in (ASM, REL_ASM):
        if not root.exists():
            continue
        for f in root.rglob("*.s"):
            if not any(k in f.name for k in ("_data", "_rodata", "_sdata")):
                continue
            cur = None
            for line in f.read_text(errors="ignore").splitlines():
                if mo := re.match(r"\.obj (\S+?),", line):
                    cur = mo[1]
                    m.setdefault(cur, set())
                    continue
                if line.startswith(".endobj"):
                    cur = None
                    continue
                if cur is not None:
                    t = line.strip()
                    if t.startswith("."):
                        m[cur].add(t.split()[0])
    _DATA_DIRECTIVES = m
    return m


def noise_symbol(s):
    """A retail-only data reference that cannot be a behaviour difference."""
    if s.startswith(("jumptable_", "__ctype")):
        return True
    dirs = data_directives().get(s)
    return bool(dirs) and dirs <= {".float", ".double"}


TYPE_SIZE = {
    "u8": 1, "s8": 1, "char": 1, "bool": 1,
    "u16": 2, "s16": 2, "short": 2,
    "u32": 4, "s32": 4, "int": 4, "unsigned": 4, "long": 4, "f32": 4,
    "float": 4, "f64": 8, "double": 8,
    "Vec3": 12, "Vec4": 16,
}


def const_int(expr):
    """Value of a constant integer expression such as `0x160 - 0x14C`, else None."""
    ops = {ast.Add: operator.add, ast.Sub: operator.sub, ast.Mult: operator.mul,
           ast.FloorDiv: operator.floordiv, ast.LShift: operator.lshift,
           ast.RShift: operator.rshift, ast.BitOr: operator.or_, ast.BitAnd: operator.and_}

    def ev(n):
        if isinstance(n, ast.Constant) and type(n.value) is int:
            return n.value
        if isinstance(n, ast.UnaryOp) and isinstance(n.op, (ast.USub, ast.UAdd)):
            v = ev(n.operand)
            return -v if isinstance(n.op, ast.USub) else v
        if isinstance(n, ast.BinOp) and type(n.op) in ops:
            return ops[type(n.op)](ev(n.left), ev(n.right))
        raise ValueError(expr)

    try:
        return ev(ast.parse(expr.strip(), mode="eval").body)
    except (SyntaxError, ValueError, TypeError, ZeroDivisionError, KeyError):
        return None


def parse_structs(path):
    """struct name -> sorted [(offset, size, field)] from one source file.

    Field offsets come from the explicit `// 0xNN` comments the units use;
    otherwise the fields are laid out cumulatively. Unknown types count as
    one word, a struct defined earlier in the file counts as its own size
    (rounded up to its alignment), arrays multiply by their count (the count
    may be a constant expression such as `[0x160 - 0x14C]`). Several
    declarators on one line (`u16 red, green;`) are separate fields.
    shortcut: fields without a comment get no natural alignment, so only a
    struct's total size is aligned; upgrade if a check needs inner offsets."""
    text = path.read_text(errors="ignore")
    structs = {}
    sized = {}  # struct name -> (sizeof, alignment) for later structs
    for m in re.finditer(r"struct (\w+) \{(.*?)\n\};", text, re.S):
        name, body = m[1], m[2]
        off = end = 0
        align = 1
        fields = []
        for line in body.splitlines():
            cm = re.search(r"//\s*0x([0-9A-Fa-f]+)", line)
            decl = line.split("//")[0].strip()
            if not decl:
                continue
            decl = re.sub(r"\bstatic\b|\bconst\b", "", decl).strip()
            # function pointer `void (*dtor)(void*, s16);`, array `void (*hooks[2])(int);`
            fp = re.match(
                r"[\w\s:*]+?\(\s*\*\s*(?P<fname>\w+)\s*"
                r"(?:\[\s*(?P<icount>[^\[\]]+?)\s*\])?\s*\)\s*\([^;]*\)\s*"
                r"(?:\[\s*(?P<ocount>[^\[\]]+?)\s*\])?;", decl)
            if fp:
                dim = fp["icount"] or fp["ocount"]
                items = [("*", fp["fname"], f"[{dim}]" if dim else None)]
            else:
                fm = re.match(
                    r"(?P<type>[\w:]+(?:\s*\*)*)\s*(?P<names>\w+(?:\s*\[[^\[\]]+\])*"
                    r"(?:\s*,\s*\w+(?:\s*\[[^\[\]]+\])*)*);", decl)
                if not fm:
                    continue
                typ = fm["type"].replace(" ", "")
                items = [(typ, n, c or None) for n, c in
                         re.findall(r"(\w+)((?:\s*\[[^\[\]]+\])*)", fm["names"])]
            for i, (typ, fld, count) in enumerate(items):
                if typ.endswith("*") or "*" in typ:
                    size = a = 4
                elif typ in sized:
                    size, a = sized[typ]
                else:
                    size = TYPE_SIZE.get(typ, 4)
                    a = size if size in (1, 2, 4, 8) else 4
                dims = [const_int(d) for d in re.findall(r"\[([^\[\]]+)\]", count or "")]
                if None in dims:
                    continue
                for dim in dims:
                    size *= dim
                if cm and i == 0:
                    off = int(cm[1], 16)
                fields.append((off, size, fld))
                off += size
                end = max(end, off)
                align = max(align, a)
        if fields:
            structs[name] = sorted(fields)
            sized[name] = (-(-end // align) * align, align)
    return structs


def mem_disp(ins):
    """(mnemonic, disp, base) of a memory access, symbol displacement -> None."""
    mnem = base_mnemonic(ins.mnem)
    if mnem not in LOADS and mnem not in STORES:
        return None
    if ins.relocs and any(r[0].startswith(("ADDR16", "ADDR32", "ADDR14"))
                          for r in ins.relocs):
        return None
    m = MEM.search(ins.ops)
    if not m:
        return None
    return mnem, int(m[1], 0), int(m[2])


def first_reg(ops):
    m = re.match(r"\s*r(\d+)", ops)
    return int(m[1]) if m else None


def registers(ops):
    return [int(x) for x in re.findall(r"\br(\d+)\b", ops)]


def immediate(ops):
    """The immediate of li/lis/addi/subi/cmpwi/... if it is a plain number."""
    toks = [t.strip() for t in ops.split(",")]
    if not toks:
        return None
    last = toks[-1]
    if IMM.match(last):
        return int(last, 0)
    return None


def tested_bits(ins):
    """Source bits that a rlwinm./clrlwi./clrrwi. tests, else None.

    `rlwinm. r0, r3, 31, 31, 31` and `rlwinm. r0, r3, 0, 30, 30` agree. The
    forms without the dot reorder too freely (byte swaps, field packing) to
    pair, so they are not compared."""
    mnem = base_mnemonic(ins.mnem)
    if not ins.mnem.endswith(".") or align_mnemonic(mnem) != "rlwinm":
        return None
    nums = [int(t, 0) for t in ins.ops.split(",")[2:]]
    if mnem == "clrlwi":
        sh, mb, me = 0, nums[0], 31
    elif mnem == "clrrwi":
        sh, mb, me = 0, 0, 31 - nums[0]
    else:
        sh, mb, me = nums
    bits = 0
    for i in range((me - mb) % 32 + 1):
        bits |= 1 << (31 - (mb + i + sh) % 32)
    return bits


def split_addis(insns):
    """{insn: k} for both halves of `addi rD, rB, sym@l` + `addi rX, rD, k`:
    our object's spelling of retail's single `addi rX, rBase, k`."""
    out = {}
    for i, head in enumerate(insns):
        if not any(r[0] == "ADDR16_LO" for r in head.relocs):
            continue
        d = first_reg(head.ops)
        for ins in insns[i + 1:]:
            k = immediate(ins.ops)
            if base_mnemonic(ins.mnem) == "addi" and not ins.relocs \
                    and k is not None and registers(ins.ops)[1:] == [d]:
                out[head] = out[ins] = k
                break
            if ins.call or first_reg(ins.ops) == d:
                break
    return out


_SYMBOLS = None
SYMBOL_LINE = re.compile(r"^(\S+) = (\.\w+):0x([0-9A-Fa-f]+);.*?\bsize:0x([0-9A-Fa-f]+)")


def data_symbols():
    """Name -> ((symbols file, section), address, size) of every sized symbol."""
    global _SYMBOLS
    if _SYMBOLS is None:
        _SYMBOLS = {}
        for path in sorted((ROOT / "config" / "GCNE7D").rglob("symbols*.txt")):
            for line in path.read_text().splitlines():
                if m := SYMBOL_LINE.match(line):
                    _SYMBOLS[m[1]] = ((path, m[2]), int(m[3], 16), int(m[4], 16))
    return _SYMBOLS


def rebase_pooled(insns, symbols, named):
    """Rewrite, in place, retail offsets that run off one symbol into another
    that ours references by name (`named`).

    Globals of one TU are pooled: retail reaches a neighbour as
    `base symbol + 0x84` where our extern declarations give `neighbour + 4`.
    The offset becomes the one inside the symbol it lands in."""
    base = {}  # register -> (symbol, offset from it)

    def land(sym, total):
        key, addr, size = symbols[sym]
        if not 0 <= total < size:
            for name in named:
                k, a, n = symbols.get(name, (None, 0, 0))
                if k == key and a <= addr + total < a + n:
                    return name, addr + total - a
        return sym, total

    for ins in insns:
        if ins.target:
            base.clear()  # reached from elsewhere: the pooled base is not the fall-through one
        mnem = base_mnemonic(ins.mnem)
        d, regs = first_reg(ins.ops), registers(ins.ops)
        new = None
        m = MEM.search(ins.ops)
        if m and mnem in LOADS | STORES and not ins.relocs and int(m[2]) in base:
            sym, off = base[int(m[2])]
            disp = int(m[1], 0)
            landed = land(sym, off + disp)
            if landed[0] != sym:
                ins.ops = f"{ins.ops[:m.start(1)]}{landed[1] - off:#x}{ins.ops[m.end(1):]}"
        elif mnem == "addi" and (ins.ops.endswith("@l") or
                                 any(r[0] == "ADDR16_LO" for r in ins.relocs)):
            if ins.sym in symbols:
                new = ins.sym, 0
        elif mnem in ("addi", "subi") and not ins.relocs and len(regs) > 1 \
                and regs[1] in base and immediate(ins.ops) is not None:
            sym, off = base[regs[1]]
            k = immediate(ins.ops) * (1 if mnem == "addi" else -1)
            new = land(sym, off + k)
            if new[0] != sym:
                head = ins.ops.rsplit(",", 1)[0]
                ins.mnem, ins.ops = "addi", f"{head},{new[1] - off:#x}"
        elif mnem == "add" and len(regs) == 3:
            new = base.get(regs[1]) or base.get(regs[2])
        elif mnem == "mr" and len(regs) == 2:
            new = base.get(regs[1])
        if ins.call:
            for r in (0, *range(3, 13)):
                base.pop(r, None)
        if d is not None and mnem not in STORES and not mnem.startswith("cmp"):
            base.pop(d, None)
            if new:
                base[d] = new


def align(a, b):
    ta = [i.token for i in a]
    tb = [i.token for i in b]
    sm = SequenceMatcher(None, ta, tb, autojunk=False)
    for block in sm.get_matching_blocks():
        for k in range(block.size):
            yield a[block.a + k], b[block.b + k]


def align_with_leftovers(a, b):
    """Aligned pairs, plus the instructions no block matched.

    Instructions are aligned on mnemonic (memory accesses also on their
    displacement), so an unrolled block on one side is simply left over
    instead of being paired against unrelated instructions. The leftovers are
    then paired per mnemonic in order: that is where a shifted offset or a
    wrong constant shows up.
    """
    # Scheduling moves an instruction out of order (retail keeps a load
    # before a store, ours after), which makes an LCS pair the wrong ones and
    # shifts every later pair. Memory tokens (mnemonic + displacement) are
    # unambiguous, so pair them exactly first, in order.
    pairs = []
    by_token_b = {}
    for j, ins in enumerate(b):
        if ":" in ins.token:
            by_token_b.setdefault(ins.token, []).append(j)
    used_b = set()
    rest_a = []
    for ins in a:
        pool = by_token_b.get(ins.token) if ":" in ins.token else None
        if pool:
            j = pool.pop(0)
            used_b.add(j)
            pairs.append((ins, b[j]))
        else:
            rest_a.append(ins)
    rest_b = [ins for j, ins in enumerate(b) if j not in used_b]

    ta = [i.token for i in rest_a]
    tb = [i.token for i in rest_b]
    sm = SequenceMatcher(None, ta, tb, autojunk=False)
    blocks = []
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag == "equal":
            pairs += [(rest_a[i1 + k], rest_b[j1 + k]) for k in range(i2 - i1)]
        else:
            blocks.append((rest_a[i1:i2], rest_b[j1:j2]))

    # The rest pairs inside its own replaced block, per mnemonic in order:
    # pairing across distant blocks invents differences between unrelated
    # regions (one switch body against another).
    for la, lb in blocks:
        by_mnem_a, by_mnem_b = {}, {}
        for ins in la:
            by_mnem_a.setdefault(align_mnemonic(ins.mnem), []).append(ins)
        for ins in lb:
            by_mnem_b.setdefault(align_mnemonic(ins.mnem), []).append(ins)
        for mnem, xs in by_mnem_a.items():
            pairs += list(zip(xs, by_mnem_b.get(mnem, [])))
    return pairs


def same_immediates(a, b):
    """The li/addi instructions of both sides that an alignment on their values
    matches. In long repetitive code the mnemonic-only alignment pairs shifted
    neighbours; a pair made of two such instructions is not a difference."""
    def keyed(insns):
        out = [((base_mnemonic(i.mnem), immediate(i.ops)), i) for i in insns
               if base_mnemonic(i.mnem) in ("li", "addi", "subi", "addic") and not i.relocs]
        return [k for k, _ in out], [i for _, i in out]

    (ka, ia), (kb, ib) = keyed(a), keyed(b)
    matched = set()
    for block in SequenceMatcher(None, ka, kb, autojunk=False).get_matching_blocks():
        matched.update(ia[block.a:block.a + block.size], ib[block.b:block.b + block.size])
    return matched


def const_env(insns, upto, lookback=12):
    # A call clobbers the argument registers: a constant set before the last
    # call is a caller leftover, not an argument of this call.
    start = max(0, upto - lookback)
    for j in range(upto - 1, start - 1, -1):
        if insns[j].call:
            start = j + 1
            break
    env = {}
    for ins in insns[start:upto]:
        if ins.target:
            env.clear()  # as in effective_disps
        mnem = base_mnemonic(ins.mnem)
        d = first_reg(ins.ops)
        if d is None:
            continue
        if ins.relocs:
            # `lis r4, sym@ha` + `addi r4, r4, sym@l`: the object shows 0, but
            # the value is a symbol address, not a constant.
            env.pop(d, None)
            continue
        imm = immediate(ins.ops)
        if mnem == "li" and imm is not None:
            env[d] = imm
        elif mnem == "lis" and imm is not None:
            env[d] = imm << 16
        elif mnem in ("addi", "subi", "addic") and imm is not None:
            regs = registers(ins.ops)
            src = regs[1] if len(regs) > 1 else None
            if mnem == "subi":
                imm = -imm
            if src == 0:
                env[d] = imm
            elif src in env:
                env[d] = env[src] + imm
            else:
                env.pop(d, None)
        else:
            env.pop(d, None)
    if upto < len(insns) and insns[upto].target:
        env.clear()  # the call itself is branched to
    return env


def arg_constants(insns, idx):
    # shortcut: 32-bit mask, not a sign: the disassembler prints `lis r3,-32768`
    # for 0x8000, and both sides must compare as the same register value.
    env = const_env(insns, idx)
    return tuple(None if env.get(r) is None else env[r] & 0xFFFFFFFF
                 for r in range(3, 11))


def effective_disps(insns):
    """Per instruction: (mnemonic, effective displacement) of a memory access.

    Tracks `addi rD, rS, k` chains, so `addi r4, r3, -8; lwz r0, 0(r4)` and
    `lwz r0, -8(r3)` compare equal: indexed and displaced addressing of the
    same address is a harmless compiler difference."""
    env = {}
    out = []
    for ins in insns:
        if ins.target:
            env.clear()  # reached from elsewhere: the value here is not the fall-through one
        mnem = base_mnemonic(ins.mnem)
        md = mem_disp(ins)
        if md:
            m, disp, base = md
            root, off = env.get(base, (base, 0))
            ins.eff = (m, disp + off, base, root)
        else:
            ins.eff = None
        out.append(ins.eff)
        d = first_reg(ins.ops)
        if d is None:
            continue
        if ins.relocs:
            env.pop(d, None)
            continue
        imm = immediate(ins.ops)
        regs = registers(ins.ops)
        if mnem in ("addi", "subi", "addic") and imm is not None and len(regs) > 1:
            src = regs[1]
            if mnem == "subi":
                imm = -imm
            if src == 0:
                env[d] = (d, imm)
            elif src in env:
                env[d] = (env[src][0], env[src][1] + imm)
            else:
                env[d] = (src, imm)
        elif mnem == "li" and imm is not None:
            env[d] = (d, imm)
        else:
            env.pop(d, None)
    return out


def addi_offsets(insns):
    """Per instruction: the offset of an `addi`/`li` writing its first
    register, relative to whatever base its source register holds (0 when the
    source is unknown). None for every other instruction."""
    env = {}
    out = []
    for ins in insns:
        if ins.target:
            env.clear()  # as in effective_disps
        mnem = base_mnemonic(ins.mnem)
        d = first_reg(ins.ops)
        regs = registers(ins.ops)
        imm = immediate(ins.ops)
        val = None
        if d is not None and not ins.relocs and imm is not None:
            if mnem in ("addi", "subi") and len(regs) > 1:
                val = env.get(regs[1], 0) + (imm if mnem == "addi" else -imm)
                env[d] = val
            elif mnem == "li":
                val = imm
                env[d] = imm
        if d is not None and val is None:
            env.pop(d, None)
        out.append(val)
    return out


def vtable_slots(insns):
    """Slot offset of every virtual/indirect call, in order.

    A call is a method pointer into the register moved to ctr, then
    `mtctr rN`, then `bctrl`. The method pointer is either a load
    `lwz rN, off(rM)` or an `addi rN, rM, off` of an already loaded vtable
    pointer, and the offset is the vtable slot (or the function-pointer
    field): a wrong slot calls a different function even when the rest of the
    code looks right. `addi rM, rBase, k` chains are folded into the
    displacement of a load (`lwz r4, 0(r3)` after `addi r4, r3, 0x54`).
    """
    effective_disps(insns)
    offsets = addi_offsets(insns)
    slots = []
    for i, ins in enumerate(insns):
        if base_mnemonic(ins.mnem) != "bctrl":
            continue
        ctr = None
        j_ctr = None
        # only mtctr writes ctr, and argument setup can sit between it and bctrl:
        # search back to the previous call, however far
        for j in range(i - 1, -1, -1):
            prev = insns[j]
            mnem = base_mnemonic(prev.mnem)
            if mnem == "mtctr":
                m = re.search(r"r(\d+)", prev.ops)
                ctr = int(m[1]) if m else None
                j_ctr = j
                break
            if mnem in CALLS:
                break
        if ctr is None:
            continue
        for j in range(j_ctr - 1, max(-1, j_ctr - 16), -1):
            prev = insns[j]
            mnem = base_mnemonic(prev.mnem)
            if mnem in CALLS:
                break
            if first_reg(prev.ops) != ctr:
                continue
            if mnem in ("lwz", "lwzx", "lwa"):
                prev.vslot = True
                if prev.eff:
                    slots.append(prev.eff[1])
                else:
                    m = MEM.search(prev.ops)
                    if m:
                        slots.append(int(m[1], 0))
            elif mnem in ("addi", "subi") and offsets[j] is not None:
                prev.vslot = True
                slots.append(offsets[j])
            break
    return slots


def symbol_accesses(insns, retail):
    """Counter of (symbol, kind): how each data symbol's low half is used.
    kind is 'addr' (the address is kept), 'load' or 'store'.  An address made
    by `addi rX, sym@l` whose next use is as the base of a load or store
    counts as that access (GC/2.7 does not fold extern loads, retail does).
    A symbol loaded where retail keeps its address (or the reverse) is an
    `extern T x` vs `extern T x[]` mix-up: a vtable pointer stored as the
    vtable's first word, a table read as its first element."""
    out = Counter()
    for i, ins in enumerate(insns):
        mnem = base_mnemonic(ins.mnem)
        if retail:
            m = re.search(r"([A-Za-z_.$][\w$.]*)@l\b", ins.ops)
            sym = m[1] if m else None
        else:
            sym = next((s for t, s in ins.relocs if t.endswith("ADDR16_LO")), None)
        if not sym or sym.startswith(".L_"):
            continue
        if mnem in LOADS:
            out[(sym, "load")] += 1
            continue
        if mnem in STORES:
            out[(sym, "store")] += 1
            continue
        if mnem not in ("addi", "addic", "ori"):
            continue
        dst = first_reg(ins.ops)
        kind = "addr"
        for nxt in insns[i + 1:i + 10]:
            nm = base_mnemonic(nxt.mnem)
            mm = MEM.search(nxt.ops)
            regs = registers(nxt.ops)
            if mm and int(mm[2]) == dst and nm in LOADS | STORES:
                if nm in STORES and regs and regs[0] == dst:
                    break            # the address itself is stored
                kind = "load" if nm in LOADS else "store"
                break
            if dst in regs:
                break                # used another way, or redefined
            if nm in CALLS or nm in ("blr", "bctr"):
                break
        out[(sym, kind)] += 1
    return out


def inline_span(body, mine):
    """(start, end) of the inlined copy of `body` in `mine`, or None.

    mwcc inlines a small function of the same TU (a destructor, an accessor)
    while retail kept the call: the body's mnemonic sequence then appears
    inside ours. 80 % of the body's instructions must line up, so a
    coincidental shape does not count. Reordering by the inliner breaks the
    sequence but not the multiset, so a 90 % multiset overlap also counts.
    """
    if not body or len(body) < 6 or len(mine) < len(body):
        return None
    ft = [base_mnemonic(i.mnem) for i in body]
    xt = [base_mnemonic(i.mnem) for i in mine]
    sm = SequenceMatcher(None, ft, xt, autojunk=False)
    blocks = [b for b in sm.get_matching_blocks() if b.size]
    if not blocks or sum(b.size for b in blocks) < 0.8 * len(ft):
        pool = Counter(xt)
        common = sum(min(n, pool[m]) for m, n in Counter(ft).items())
        if common < 0.9 * len(ft):
            return None
        return 0, len(mine)
    return blocks[0].b, blocks[-1].b + blocks[-1].size


NOWRITE = {"cmpw", "cmplw", "cmpwi", "cmplwi", "cmp", "cmpl", "cmpi", "cmpli",
           "mtctr", "mtlr", "mtspr", "mtcrf", "mtxer", "tw", "twi", "dcbf",
           "dcbst", "dcbz", "dcbi", "icbi", "sync", "isync", "fcmpu", "fcmpo"}


def call_arg_states(insns):
    """Per call site: key, and the state of r4..r10 at the call.

    The state is 'in' (still the function's incoming value), 'set' (written
    since the last call and not read again before the call: an argument for
    it), 'tmp' (written and read: a temporary) or None (clobbered by an
    earlier call). At a variadic call (`crclr`/`crset`) a register that was
    written and only used to address a load or store is 'base': its callee
    saves r4..r10, so nothing else tells it from an argument. A linear scan:
    branches are ignored, so a merge point can be misjudged. The key is the
    callee's base name, or the vtable slot of a bctrl, with its occurrence
    number, so the k-th call to the same target pairs across both sides.
    """
    state = {r: "in" for r in range(4, 11)}
    params = set()
    seen = Counter()
    out = []
    slot = None
    variadic = False
    for ins in insns:
        mnem = base_mnemonic(ins.mnem)
        regs = registers(ins.ops)
        if mnem in ("crclr", "crset"):
            variadic = True
        if mnem == "lwz" and regs[:1] == [12]:
            m = MEM.search(ins.ops)
            if m and int(m[2]) == 12:
                slot = int(m[1], 0)
        key = None
        if mnem == "bctrl":
            key = f"vslot {slot:#x}" if slot is not None else "bctrl"
        elif mnem in ("bl", "b") and ins.call and not IGNORE_CALL.match(ins.call) \
                and not ins.call.startswith(".L_"):
            key = norm_call(ins.call)
        if key is not None:
            seen[key] += 1
            # shortcut: a variadic argument that is also dereferenced and used
            # no other way reads as 'base' too; upgrade if one is ever missed
            out.append(((key, seen[key]), {r: "tmp" if v == "base" and not variadic else v
                                           for r, v in state.items()}))
            variadic = False
            for r in state:
                state[r] = None
            slot = None
            continue
        if mnem in CALLS:
            continue
        # only a GPR first operand is a written GPR (lfs f1, 0(r5) reads r5)
        writes = mnem not in STORES and mnem not in NOWRITE and regs \
            and re.match(r"\s*r\d", ins.ops) is not None
        dst = regs[0] if writes else None
        srcs = regs[1:] if writes else regs
        m = MEM.search(ins.ops) if mnem in LOADS | STORES else None
        for r in srcs:
            if r in state:
                if state[r] == "in":
                    params.add(r)
                elif state[r] in ("set", "base"):
                    # read again: a temporary, or so far only an address
                    state[r] = "base" if m and int(m[2]) == r and srcs.count(r) == 1 \
                        else "tmp"
        if dst in state:
            state[dst] = "set"
    return out, params


def stores_via_r3(insns):
    """Stores whose base register still holds the incoming r3 (directly or
    copied by mr), followed linearly: volatile copies die at a call."""
    alias = {3}
    n = 0
    for ins in insns:
        mnem = base_mnemonic(ins.mnem)
        regs = registers(ins.ops)
        if ins.call and IGNORE_CALL.match(ins.call):
            continue             # _savegpr/_restgpr keep r3
        if ins.call or mnem in ("bl", "bctrl", "blrl"):
            alias = {r for r in alias if r >= 14}
            continue
        if mnem in STORES:
            m = MEM.search(ins.ops)
            if m and int(m[2]) in alias:
                n += 1
            elif not m and mnem.endswith("x") and any(r in alias for r in regs[1:3]):
                n += 1           # stwx rS, rA, rB
            continue
        if mnem in NOWRITE or mnem in CALLS or not regs \
                or re.match(r"\s*r\d", ins.ops) is None:
            continue
        dst = regs[0]
        if mnem in ("mr", "or") and len(regs) >= 2 and regs[1] in alias \
                and (mnem == "mr" or regs[1] == regs[-1]):
            alias.add(dst)
        elif ((mnem == "addi" and len(regs) >= 2 and regs[1] in alias)
              or (mnem == "add" and any(r in alias for r in regs[1:3]))) \
                and not ins.relocs:
            alias.add(dst)       # a pointer into the same object
        else:
            alias.discard(dst)
    return n


_CALLEE_PARAMS = None


def callee_params(name):
    """Argument registers r4..r10 the retail function `name` reads before
    writing them, or still holds untouched at its first call (it may pass
    them on), by a linear scan; None when it is not in the retail asm."""
    global _CALLEE_PARAMS
    if _CALLEE_PARAMS is None:
        _CALLEE_PARAMS = {}
        for base in (ASM, REL_ASM):
            for path in sorted(base.rglob("*.s")):
                for fn, insns in parse_asm(path).items():
                    sites, params = call_arg_states(insns)
                    used = set(params)
                    if sites:
                        # still intact at its first call: maybe passed on
                        used |= {r for r, st in sites[0][1].items() if st == "in"}
                    _CALLEE_PARAMS[norm_call(fn)] = used
    return _CALLEE_PARAMS.get(name)


def arg_reg_diffs(retail, mine):
    """Argument registers retail sets or passes through for a call, ours not.

    - retail writes rK (K >= 4) right before a call and never reads it again,
      ours leaves rK alone: an argument our declaration of the callee lacks
      (the callee then reads a stale register).
    - retail leaves an incoming parameter rK untouched up to a call (a hidden
      pass-through argument), ours overwrites rK before it.

    A direct callee that never reads rK in its retail code drops the finding;
    a virtual call (vslot) cannot be checked and keeps it.
    """
    rsites, rparams = call_arg_states(retail)
    msites, _ = call_arg_states(mine)
    mmap = dict(msites)
    out = []
    for key, rs in rsites:
        ms = mmap.get(key)
        if ms is None:
            continue
        used = None if key[0].startswith(("vslot", "bctrl")) else callee_params(key[0])
        for r in range(4, 11):
            if used is not None and r not in used:
                continue         # the callee never reads rK: not an argument
            if rs[r] in ("set", "tmp") and ms[r] in (None, "in"):
                # a missing argument only counts when ours sets no higher one
                # either (else it is a different calling shape, scored elsewhere)
                if not any(ms[q] in ("set", "tmp", "base") for q in range(r + 1, 11)):
                    kind = "arg_reg_diff" if rs[r] == "set" else "arg_reg_maybe"
                    out.append((kind, f"call {key[0]} #{key[1]}: retail sets r{r} "
                                      f"for it{'' if rs[r] == 'set' else ' (also used before)'}, ours not"))
            elif rs[r] == "in" and r in rparams and ms[r] in ("set", "tmp", "base"):
                out.append(("arg_reg_diff", f"call {key[0]} #{key[1]}: retail passes "
                                            f"incoming r{r} through, ours overwrites it"))
    return out


def _call_sites(insns):
    """(key, index) per call, keyed like call_arg_states."""
    out = []
    seen = Counter()
    slot = None
    for i, ins in enumerate(insns):
        mnem = base_mnemonic(ins.mnem)
        regs = registers(ins.ops)
        if mnem == "lwz" and regs[:1] == [12]:
            m = MEM.search(ins.ops)
            if m and int(m[2]) == 12:
                slot = int(m[1], 0)
        key = None
        if mnem == "bctrl":
            key = f"vslot {slot:#x}" if slot is not None else "bctrl"
            slot = None
        elif mnem in ("bl", "b") and ins.call and not IGNORE_CALL.match(ins.call) \
                and not ins.call.startswith(".L_"):
            key = norm_call(ins.call)
        if key is not None:
            seen[key] += 1
            out.append(((key, seen[key]), i))
    return out


def _arg_source(insns, i, reg, depth=0):
    """What last wrote `reg` before instruction i, in this basic run: 'in'
    (nothing: an incoming value), 'call', 'branch', or (mnemonic, disp,
    base, index). A mr is followed to its source."""
    for j in range(i - 1, -1, -1):
        ins = insns[j]
        mnem = base_mnemonic(ins.mnem)
        if mnem in CALLS:
            if mnem == "bl" and ins.call and IGNORE_CALL.match(ins.call):
                continue
            return "call" if mnem in ("bl", "bctrl") else "branch"
        if mnem == "blr":
            return "branch"
        regs = registers(ins.ops)
        if mnem in STORES or mnem in NOWRITE or not regs \
                or not re.match(r"\s*r\d", ins.ops) or regs[0] != reg:
            continue
        if mnem == "stwu" or mnem.endswith("u") and mnem in LOADS:
            return "other"
        if mnem == "mr" and len(regs) > 1 and depth < 4:
            return _arg_source(insns, j, regs[1], depth + 1)
        m = MEM.search(ins.ops)
        if m:
            return (mnem, int(m[1], 0), int(m[2]), j)
        if mnem in ("addi", "subi") and len(regs) > 1:
            imm = immediate(ins.ops)
            return (mnem, imm, regs[1], j)
        if mnem in ("li", "lis"):
            return ("li", immediate(ins.ops), None, j)
        return (mnem, None, None, j)
    return "in"


def arg_value_diffs(retail, mine):
    """Argument values that differ in kind at the same call.

    Only three shapes, each a known bug class:
    - ours passes the same value in r3 and r4 and retail does not (an object
      given again to a method that already gets `this`);
    - retail computes an address off a pointer (addi/subi, not the stack)
      where ours loads through it, or the reverse (a header or field address
      passed as its contents);
    - retail loads an argument where ours passes a constant, or the reverse.
    """
    rstate = dict(call_arg_states(retail)[0])
    mcalls = dict(_call_sites(mine))
    out = []
    for key, ri in _call_sites(retail):
        mi = mcalls.get(key)
        if mi is None:
            continue
        st = rstate.get(key, {})
        rsrc = {r: _arg_source(retail, ri, r) for r in range(3, 9)}
        msrc = {r: _arg_source(mine, mi, r) for r in range(3, 9)}

        def same(a, b):
            return isinstance(a, tuple) and isinstance(b, tuple) and a[3] == b[3]

        if same(msrc[3], msrc[4]) and not same(rsrc[3], rsrc[4]) \
                and st.get(4) == "set":
            out.append(("arg_value_diff", f"call {key[0]} #{key[1]}: ours passes the "
                                          f"r3 value again in r4, retail sets r4 apart"))
            continue
        for r in range(3, 9):
            if r >= 4 and st.get(r) != "set":
                continue
            a, b = rsrc[r], msrc[r]
            if not (isinstance(a, tuple) and isinstance(b, tuple)):
                continue
            ka = "addr" if a[0] in ("addi", "subi") and a[2] not in (1, None) else \
                "load" if a[0] in LOADS and a[2] != 1 and a[0] != "lwzx" else \
                "const" if a[0] == "li" and a[1] is not None else None
            kb = "addr" if b[0] in ("addi", "subi") and b[2] not in (1, None) else \
                "load" if b[0] in LOADS and b[2] != 1 and b[0] != "lwzx" else \
                "const" if b[0] == "li" and b[1] is not None else None
            if ka and kb and ka != kb and {ka, kb} != {"addr", "const"}:
                out.append(("arg_value_diff", f"call {key[0]} #{key[1]}: r{r} retail "
                                              f"{ka} ({a[0]} {a[1]}), ours {kb} ({b[0]} {b[1]})"))
    return out


def audit_function(name, retail, mine, mine_all=None, retail_all=None,
                   structs=None, show_noise=False):
    score = 0
    details = []

    def add(kind, msg):
        nonlocal score
        score += WEIGHTS[kind]
        details.append((WEIGHTS[kind], msg))

    rebase_pooled(retail, data_symbols(), {i.sym for i in mine if i.sym})

    # Ours inlined a callee that retail kept as a call (mwcc inlines small
    # functions of the same TU): that call is not missing and its callees are
    # not a mis-alignment. Only functions of our own object can be inlined...
    # unless the callee itself was inlined away: then its retail body from the
    # same unit's asm is what to look for inside ours.
    inlined = {}
    by_norm = {}
    if mine_all:
        for sym, body in mine_all.items():
            by_norm.setdefault(norm_call(sym), body)
    retail_norm = {}
    if retail_all:
        for sym, body in retail_all.items():
            retail_norm.setdefault(norm_call(sym), body)
    for c in sorted({norm_call(i.call) for i in retail if i.call}
                    - {norm_call(i.call) for i in mine if i.call}):
        body = by_norm.get(c) or retail_norm.get(c)
        if inline_span(body, mine) is not None:
            inlined[c] = {norm_call(i.call) for i in body if i.call}

    # Calls (and vtable slots, data references) made by a same-unit helper
    # that our function calls are not missing: mwcc kept the helper out of
    # line where retail inlined it into this function.
    helper_calls = set()
    helper_slots = set()
    helper_data = set()
    if mine_all:
        seen = set()
        queue = [i.call for i in mine if i.call in mine_all]
        while queue and len(seen) < 16:
            h = queue.pop()
            if h in seen:
                continue
            seen.add(h)
            helper_calls.add(norm_call(h))
            for hi in mine_all[h]:
                if hi.call:
                    helper_calls.add(norm_call(hi.call))
                    if hi.call in mine_all:
                        queue.append(hi.call)
                if hi.sym:
                    helper_data.add(hi.sym)
            helper_slots.update(vtable_slots(mine_all[h]))

    # Call names are compared by base name, and only the retail-only
    # direction is scored: ours-only calls are retail's inlined copies or an
    # MSL alias, a known false positive.
    rcalls = Counter(norm_call(i.call) for i in retail if i.call and not IGNORE_CALL.match(i.call))
    mcalls = Counter(norm_call(i.call) for i in mine if i.call and not IGNORE_CALL.match(i.call))
    for c in sorted(set(rcalls) - set(mcalls)):
        if c in inlined or c in helper_calls:
            continue
        add("call_missing", f"retail calls {c} x{rcalls[c]}, ours never")

    rdata = Counter(i.sym for i in retail if i.sym)
    mdata = Counter(i.sym for i in mine if i.sym)
    for s in sorted(set(rdata) - set(mdata)):
        if s in helper_data:
            continue
        if noise_symbol(s) and not show_noise:
            continue
        add("data_missing", f"retail references {s} x{rdata[s]}, ours never")

    racc = symbol_accesses(retail, True)
    macc = symbol_accesses(mine, False)
    rkinds, mkinds = {}, {}
    for (sym, kind) in racc:
        rkinds.setdefault(sym, set()).add(kind)
    for (sym, kind) in macc:
        mkinds.setdefault(sym, set()).add(kind)
    for sym in sorted(set(rkinds) & set(mkinds)):
        r = rkinds[sym] & {"addr", "load"}
        m = mkinds[sym] & {"addr", "load"}
        if r and m and r != m:
            add("access_diff", f"{sym}: retail {'/'.join(sorted(rkinds[sym]))}, "
                               f"ours {'/'.join(sorted(mkinds[sym]))}")

    rslots = set(vtable_slots(retail))
    mslots = set(vtable_slots(mine))
    for r in sorted(rslots - mslots - helper_slots):
        add("vtable_diff", f"virtual call slot: retail {r:#x}, ours never")

    reff = effective_disps(retail)
    meff = effective_disps(mine)
    # a method-pointer load is compared by the vtable check, not as a field
    rdisp = Counter((m[0], m[1]) for ins, m in zip(retail, reff)
                    if m and not ins.vslot and m[2] not in (1, 13))
    mdisp = Counter((m[0], m[1]) for ins, m in zip(mine, meff)
                    if m and not ins.vslot and m[2] not in (1, 13))
    # A retail-only offset next to an ours-only offset of the same access
    # (same mnemonic, within 8 bytes) is one field at the wrong offset in our
    # struct model, not two unrelated accesses.
    rmiss = set(rdisp) - set(mdisp)
    mextra = set(mdisp) - set(rdisp)
    for d in sorted(rmiss):
        near = sorted((e for e in mextra if e[0] == d[0] and 0 < abs(e[1] - d[1]) <= 8),
                      key=lambda e: abs(e[1] - d[1]))
        if near:
            add("disp_shift", f"retail {d[0]} {d[1]:#x}, ours {near[0][0]} "
                              f"{near[0][1]:#x} instead: a field at the wrong offset?")
        else:
            add("disp_missing", f"retail accesses {d[0]} {d[1]:#x} off a non-stack base, ours never")

    # Struct-field gaps: an access inside a struct's span, between two of its
    # fields, while the same function also hits fields of that struct: a field
    # is probably missing from our model (which shifts everything after it).
    if structs:
        covered = set()
        for fields in structs.values():
            for off, size, _ in fields:
                covered.update(range(off, off + size))
        hit_structs = {}
        for _, d in rdisp:
            for sname, fields in structs.items():
                lo = fields[0][0]
                hi = max(o + sz for o, sz, _ in fields)
                if lo <= d < hi and any(o <= d < o + sz for o, sz, _ in fields):
                    hit_structs.setdefault(sname, set()).add(d)
        gaps = set()
        for _, d in rdisp:
            if d in covered:
                continue
            for sname, fields in structs.items():
                lo = fields[0][0]
                hi = max(o + sz for o, sz, _ in fields)
                if lo <= d < hi and len(hit_structs.get(sname, ())) >= 2:
                    before = max((o for o, _, _ in fields if o < d), default=None)
                    after = min((o for o, _, _ in fields if o > d), default=None)
                    if d not in gaps:
                        gaps.add(d)
                        add("field_gap",
                            f"retail access at {d:#x} falls in a gap of {sname} "
                            f"({before:#x}..{after:#x}): a field may be missing"
                            if before is not None and after is not None else
                            f"retail access at {d:#x} past the fields of {sname}")
                    break

    rconst = Counter()
    mconst = Counter()
    for i, ins in enumerate(retail):
        if ins.call and not IGNORE_CALL.match(ins.call):
            args = arg_constants(retail, i)
            if any(a is not None for a in args):
                rconst[(norm_call(ins.call), args)] += 1
    for i, ins in enumerate(mine):
        if ins.call and not IGNORE_CALL.match(ins.call):
            # all-unknown calls stay: they are the compatible candidates below
            mconst[(norm_call(ins.call), arg_constants(mine, i))] += 1
    for key in sorted(set(rconst) - set(mconst), key=str):
        # only report a constant mismatch when ours calls the same target and
        # both sides know the value of an argument register that differs; a
        # call we never make is already scored, and a register ours computes
        # (None) cannot contradict retail's constant. A candidate that agrees
        # wherever both are known (ours just computed the value) explains the
        # retail call: one ternary can replace two constant call sites.
        same_target = [k for k in mconst if k[0] == key[0]]
        if any(all(a is None or b is None or a == b
                   for a, b in zip(key[1], k[1])) for k in same_target):
            continue
        differing = []
        for k in same_target:
            bad = [(i, a, b) for i, (a, b) in enumerate(zip(key[1], k[1]))
                   if a is not None and b is not None and a != b]
            if bad:
                differing.append((k, bad))
        if differing:
            k, bad = differing[0]
            what = ", ".join(f"arg{i} retail {a:#x} ours {b:#x}" for i, a, b in bad)
            add("const_arg_diff",
                f"retail {key[0]}({fmt_args(key[1])}) x{rconst[key]}: {what}")

    for kind, msg in arg_reg_diffs(retail, mine):
        add(kind, msg)
    for kind, msg in arg_value_diffs(retail, mine):
        add(kind, msg)

    # A parameter retail reads that ours never touches (nor keeps intact for
    # a call): our signature lacks it, and an argument the callers pass in
    # r5 is read from r4 instead (or not at all).
    rparams = call_arg_states(retail)[1]
    msites, mparams = call_arg_states(mine)
    mused = set(mparams)
    for _, st in msites:
        mused |= {r for r, v in st.items() if v == "in"}
        break
    for r in sorted(rparams - mused):
        add("param_unused", f"retail reads parameter r{r}, ours never uses it")

    # Retail stores through the incoming r3 (a hidden result slot, or the
    # object), ours never does: typically a small struct returned by value
    # that GC/2.7 hands back in r3 while the callers pass a result pointer.
    if stores_via_r3(retail) and not stores_via_r3(mine):
        add("result_ptr", "retail stores through the incoming r3, ours never "
                          "(a result returned by value instead of through the pointer?)")

    same_calls = rcalls == mcalls
    split = split_addis(mine)
    # retail spells a copy `addi rD,rS,0`; ours may spell it `mr`, which leaves
    # the retail `addi` to pair with an unrelated one
    spare_mr = sum(i.mnem == "mr" for i in mine) > sum(i.mnem == "mr" for i in retail)
    same_imm = same_immediates(retail, mine)
    for r, m in align_with_leftovers(retail, mine):
        if r.call and m.call and norm_call(r.call) != norm_call(m.call) \
                and not IGNORE_CALL.match(r.call) and not IGNORE_CALL.match(m.call):
            if same_calls or norm_call(r.call) in inlined \
                    or norm_call(m.call) in inlined.get(norm_call(r.call), ()):
                # same call multiset: the pair is a reordering, not a diff
                continue
            add("call_diff", f"aligned call: retail {r.call}, ours {m.call}")
        rsym = {s for s in operand_symbols(r.ops)} - {r.call}
        msym = {s for s in operand_symbols(m.ops)} - {m.call}
        rsym = {s for s in rsym if not s.startswith(".L_")}
        msym = {s for s in msym if not s.startswith(".L_")}
        if rsym and msym and rsym != msym:
            add("symbol_diff", f"aligned {r.mnem}: retail {sorted(rsym)}, ours {sorted(msym)}")
        rd = r.eff
        md = m.eff
        if rd and md and rd[2] not in (1, 13) and md[2] not in (1, 13) \
                and rd[2] == md[2] and rd[1] != md[1]:
            add("disp_diff", f"aligned {r.mnem}: retail {rd[1]:#x}(r{rd[2]}), "
                             f"ours {md[1]:#x}(r{md[2]})")
        mnem = base_mnemonic(r.mnem)
        if r in same_imm and m in same_imm:
            pass
        elif mnem == "li":
            ri, mi = immediate(r.ops), immediate(m.ops)
            if ri is not None and mi is not None and ri != mi:
                add("li_diff", f"aligned li: retail {ri:#x}, ours {mi:#x}")
        elif mnem in ("addi", "subi", "addic"):
            regs = registers(r.ops) + registers(m.ops)
            if 1 not in regs:
                ri, mi = immediate(r.ops), split.get(m, immediate(m.ops))
                # the pairing may land on another symbol's address or on the
                # wrong copy of a split: any split with retail's offset will do
                explained = (m.relocs or m in split) and ri in split.values()
                explained = explained or (ri == 0 and spare_mr)
                if ri is not None and mi is not None and ri != mi and not explained:
                    add("addi_diff", f"aligned {r.mnem}: retail {ri:#x}, ours {mi:#x}")
        elif mnem in ("cmpwi", "cmplwi", "cmpw", "cmplw"):
            ri, mi = immediate(r.ops), immediate(m.ops)
            if ri is not None and mi is not None and ri != mi:
                add("cmp_diff", f"aligned {r.mnem}: retail {ri:#x}, ours {mi:#x}")
        elif mnem == "rlwinm" or mnem.startswith("clr"):
            ri, mi = tested_bits(r), tested_bits(m)
            if ri is not None and mi is not None and ri != mi:
                add("mask_diff", f"aligned {r.mnem}: retail tests {ri:#x}, ours {mi:#x}")

    details.sort(key=lambda d: -d[0])
    return score, details


def fmt_args(args):
    return ", ".join("?" if a is None else hex(a) for a in args)


def changed_sources(rev):
    """Paths changed since `rev` (committed, merged and uncommitted) plus
    untracked files, so a --since run sees a unit the worker just edited."""
    diff = subprocess.run(["git", "-C", str(ROOT), "diff", "--name-only", rev],
                          capture_output=True, text=True)
    if diff.returncode != 0:
        raise SystemExit(f"git diff {rev} failed: {diff.stderr.strip()}")
    paths = set(diff.stdout.split())
    untracked = subprocess.run(
        ["git", "-C", str(ROOT), "ls-files", "--others", "--exclude-standard"],
        capture_output=True, text=True)
    paths.update(untracked.stdout.split())
    return paths


def equivalent_calls(text):
    """(src, src_dir) of every Equivalent("...", ...) call; other keyword
    arguments (cflags=[...] etc.) may follow, so the call is read to its
    balanced closing parenthesis before looking for src_dir."""
    for m in re.finditer(r'Equivalent\("([^"]+)"', text):
        depth, i = 1, m.end()
        while i < len(text) and depth:
            depth += {"(": 1, ")": -1}.get(text[i], 0)
            i += 1
        args = text[m.end():i]
        sd = re.search(r'\bsrc_dir\s*=\s*"([^"]*)"', args)
        yield m[1], (sd[1] if sd else "")


def equivalent_units():
    text = CONFIGURE.read_text()
    out = []
    for src, src_dir in equivalent_calls(text):
        stem = re.sub(r"\.(?:cpp|c|cp)$", "", src)
        if src.startswith(("rel/", "auto/")) or "rel" in src_dir:   # auto/ is the REL carve
            asm = REL_ASM / (stem + ".s")
        else:
            asm = ASM / (stem + ".s")
        obj = OBJ / (stem + ".o")
        src_path = ROOT / src_dir / src if src_dir else ROOT / "src" / src
        out.append((src, src_path, asm, obj))
    return out


# --- prototype check (--protos) ---------------------------------------------
# Argument registers as bits: r3..r10 are bits 0..7, f1..f8 bits 8..15.
ARG_BIT = {**{f"r{n}": 1 << (n - 3) for n in range(3, 11)},
           **{f"f{n}": 1 << (n + 7) for n in range(1, 9)}}
ALL_ARGS = 0xFFFF
# instructions whose first operand is read, not written
READS_FIRST = re.compile(r"^(?:st|psq_st|cmp|fcmp|ps_cmp|mt|dcb|icb|tw|b)")
LIVE_ASM = re.compile(r"\s*/\*[^*]*\*/\s*(\S+)\s*(.*)")
FLOAT_TYPE = re.compile(r"\b(?:(?:ig)?[fF](?:32|64)|float|double)\b")
WIDE_TYPE = re.compile(r"\b(?:(?:ig)?[usUS]64|OSTime|long\s+long)\b")
STRUCT_DEF = re.compile(r"\b(?:struct|class|union)\s+(\w+)\s*[:{]|\}\s*(\w+)\s*;")
NOT_A_TYPE = re.compile(r"\b(?:return|else|do|goto|new|delete|case|throw|typedef|if|while)\b")


def live_blocks(lines):
    """Basic blocks of one retail function: [items, successors]; an item is
    (read mask, write mask, callee or None)."""
    blocks, labels, targeted = [[[], []]], {}, set()
    dispatch = []
    open_block = True

    def split(fallthrough):
        nonlocal open_block
        blocks.append([[], []])
        if fallthrough:
            blocks[-2][1].append(len(blocks) - 1)
        open_block = True

    for line in lines:
        if LABEL.match(line.strip()):
            split(open_block)
            labels[line.strip()[:-1]] = len(blocks) - 1
            continue
        m = LIVE_ASM.match(line)
        if not m:
            continue
        mnem, ops = m[1].rstrip("+-"), m[2]
        items, succ = blocks[-1]
        if mnem in ("bctrl", "blrl"):
            items.append((0, ALL_ARGS, "*"))
        elif mnem == "bctr":
            dispatch.append(len(blocks) - 1)
            items.append((0, 0, "*tail"))
            split(False)
            open_block = False
        elif mnem in ("blr", "rfi"):
            split(False)
            open_block = False
        elif mnem.startswith("b") and not mnem.endswith("lr"):
            target = ops.split(",")[-1].strip()
            if target.startswith(".L_"):
                succ.append(target)
                targeted.add(target)
            elif target and not IGNORE_CALL.match(target):
                items.append((0, ALL_ARGS if mnem == "bl" else 0, target.strip('"')))
            if mnem != "bl":
                split(mnem != "b")
                open_block = mnem != "b"
        else:
            regs = [ARG_BIT.get(t, 0) for t in re.findall(r"(?<![\w.$@])[rf]\d+\b", ops)]
            if not any(regs):
                continue
            write = 0
            if not READS_FIRST.match(mnem):
                write = regs[0]
                if not mnem.startswith("rlwimi"):
                    regs = regs[1:]
            read = 0
            for r in regs:
                read |= r
            items.append((read, write, None))
    # a jump table reaches the labels no branch names
    table = [b for name, b in labels.items() if name not in targeted]
    for b in dispatch:
        blocks[b][1].extend(table)
    for b in blocks:
        b[1] = [labels[x] if isinstance(x, str) else x for x in b[1]
                if not isinstance(x, str) or x in labels]
    return blocks


def live_in(blocks, known, indirect):
    """Argument registers read before being written, given the callees'."""
    live = [0] * len(blocks)
    changed = True
    while changed:
        changed = False
        for n in range(len(blocks) - 1, -1, -1):
            items, succ = blocks[n]
            cur = 0
            for t in succ:
                cur |= live[t]
            for read, write, callee in reversed(items):
                if callee is not None:
                    read = indirect if callee[0] == "*" else known.get(callee, 0)
                cur = cur & ~write | read
            if cur != live[n]:
                live[n] = cur
                changed = True
    return live[0]


def stale_args(blocks):
    """(callee, registers an earlier call clobbered on every path) per call: a
    caller that leaves one like that is not passing an argument in it."""
    stale = [None] * len(blocks)
    stale[0] = 0
    queue = [0]
    calls = {}
    while queue:
        n = queue.pop()
        cur = stale[n]
        for at, (_, write, callee) in enumerate(blocks[n][0]):
            if callee is None:
                cur &= ~write
            else:
                calls[n, at] = (callee, cur)
                if write:           # r3 and f1 hold the result
                    cur = ALL_ARGS & ~(ARG_BIT["r3"] | ARG_BIT["f1"])
        for t in blocks[n][1]:
            new = cur if stale[t] is None else stale[t] & cur
            if new != stale[t]:
                stale[t] = new
                queue.append(t)
    return calls.values()


def retail_args():
    """Function -> (registers it reads, registers that may also reach an
    indirect call unchanged, variadic), to a fixpoint over the call graph.
    A register that some caller leaves stale is not an argument."""
    funcs, variadic = {}, set()
    for root in (ASM, REL_ASM):
        for f in root.rglob("*.s"):
            text = f.read_text(errors="ignore")
            for m in re.finditer(r"^\.fn \"?([^\s,\"]+)\"?.*\n((?:.*\n)*?)\.endfn", text, re.M):
                if m[1] in funcs:
                    continue
                lines = m[2].splitlines()
                funcs[m[1]] = live_blocks(lines)
                if any("bne cr1," in ln for ln in lines[:12]):
                    variadic.add(m[1])
    callers = {}
    for name, blocks in funcs.items():
        for items, _ in blocks:
            for _, _, callee in items:
                if callee in funcs:
                    callers.setdefault(callee, set()).add(name)
    garbage = {}
    for blocks in funcs.values():
        for callee, stale in stale_args(blocks):
            garbage[callee] = garbage.get(callee, 0) | stale
    out = []
    for indirect in (0, ALL_ARGS):
        known = {}
        queue = set(funcs)
        while queue:
            name = queue.pop()
            live = live_in(funcs[name], known, indirect) & ~garbage.get(name, 0)
            if name in variadic:
                live = 1
            elif not indirect:
                # f8 read without f1..f7 is an uninitialised register (the w
                # of a vector copy), not an eighth float argument
                floats = live >> 8
                live = live & 0xFF | (floats & ~(floats + 1) & (floats ^ floats + 1)) << 8
            if live != known.get(name, 0):
                queue.update(callers.get(name, ()))
            known[name] = live
        out.append(known)
    return {n: (out[0][n], out[1][n], n in variadic) for n in funcs}


def split_params(text):
    out, depth, cur = [], 0, ""
    for ch in text:
        depth += (ch in "(<[") - (ch in ")>]")
        if ch == "," and depth == 0:
            out.append(cur)
            cur = ""
        else:
            cur += ch
    out = [p.strip() for p in out + [cur]]
    return [p for p in out if p and p != "void"]


def struct_names(text):
    return ({a or b for a, b in STRUCT_DEF.findall(text)}
            | set(re.findall(r"\btypedef\s+igRef<[^;]*>\s*(\w+)\s*;", text)))


def declarations(path, names, shared):
    """(function, int registers, float registers, variadic, is definition,
    line) of every prototype in a source file, plus the calls per name.
    `shared` has the struct names of the headers: a struct returned by value
    takes r3 for its address."""
    text = path.read_text(errors="ignore")
    blank = lambda m: re.sub(r"[^\n]", " ", m[0])
    text = re.sub(r"/\*.*?\*/|//[^\n]*", blank, text, flags=re.S)
    uses = Counter(re.findall(r"\b(\w+)\s*\(", text))
    text = re.sub(r"^[ \t]*#(?:[^\n]*\\\n)*[^\n]*", blank, text, flags=re.M)
    text = re.sub(r'extern\s*"C(?:\+\+)?"|__declspec\s*\([^()]*(?:\([^()]*\))?[^()]*\)', blank, text)
    structs = struct_names(text) | shared
    out = []
    for m in re.finditer(r"\b(\w+)\s*\(", text):
        if m[1] not in names:
            continue
        start = max(text.rfind(c, 0, m.start()) for c in ";{}")
        prefix = text[start + 1:m.start()].strip()
        if not re.fullmatch(r"[\w\s*&]*\w[\w\s*&]*", prefix) or NOT_A_TYPE.search(prefix):
            continue
        depth, end = 1, m.end()
        while end < len(text) and depth:
            depth += (text[end] == "(") - (text[end] == ")")
            end += 1
        after = text[end:end + 40].lstrip()
        if not after.startswith((";", "{", ",", "throw")):
            continue
        by_ref = re.search(r"[*&]", prefix)
        ints = int(not by_ref and prefix.split()[-1] in structs)
        floats = 0
        params = split_params(text[m.end():end - 1])
        for p in params:
            if p == "...":
                continue
            by_value = not re.search(r"[*&(\[]", p)
            if by_value and FLOAT_TYPE.search(p):
                floats += 1
            elif by_value and WIDE_TYPE.search(p):
                ints += ints % 2 + 2
            else:
                ints += 1
        out.append((m[1], min(ints, 8), min(floats, 8), "..." in params,
                    after.startswith("{"), text.count("\n", 0, m.start()) + 1))
        uses[m[1]] -= 1
    return out, uses


def arg_counts(mask):
    return (mask & 0xFF).bit_length(), (mask >> 8).bit_length()


def require_unit(args, names):
    """--unit is a substring filter: a value that matches nothing must not read as a clean audit."""
    if args.unit and not any(args.unit in n for n in names):
        raise SystemExit(f"--unit {args.unit!r} matches no Equivalent unit "
                         "(names are relative to src/ as configure.py writes them)")


def audit_protos(args):
    """List declarations in Equivalent units with fewer parameters than the
    callee takes. The callee's retail code decides; its definition and the
    other units' declarations settle what only an indirect call can read."""
    retail = retail_args()
    by_path = {}
    paths = {p for ext in ("c", "cpp", "cp", "h", "hpp") for d in ("src", "include")
             for p in (ROOT / d).rglob(f"*.{ext}")}
    equiv = {src_path: src for src, src_path, _, _ in equivalent_units()}
    shared = set()
    for p in paths:
        if p.suffix in (".h", ".hpp"):
            shared |= struct_names(p.read_text(errors="ignore"))
    for p in paths | {p for p in equiv if p.exists()}:
        by_path[p] = declarations(p, retail, shared)
    definition, others = {}, {}
    require_unit(args, [str(p.relative_to(ROOT)) for p in by_path])
    for p, (decls, _) in by_path.items():
        for name, ints, floats, _, is_def, _ in decls:
            others.setdefault(name, Counter())[(ints, floats)] += 1
            if is_def:
                definition[name] = (ints, floats)
    changed = changed_sources(args.since) if args.since else None
    rows, checked = [], 0
    for p, (decls, uses) in sorted(by_path.items()):
        rel = str(p.relative_to(ROOT))
        if p not in equiv and p.suffix not in (".h", ".hpp") and not args.all_units:
            continue
        if (args.unit and args.unit not in rel) or (changed is not None and rel not in changed):
            continue
        for name, ints, floats, dots, is_def, line in decls:
            if args.function and name != args.function:
                continue
            if not is_def and uses[name] <= 0 and p in equiv:
                continue        # never called (unused, or only its address)
            checked += 1
            if dots:
                continue
            read, maybe, _ = retail[name]
            need = arg_counts(read)
            loose = arg_counts(maybe)
            seen = [definition[name]] if name in definition else list(others[name])
            top = (max(c[0] for c in seen), max(c[1] for c in seen))
            if ints < need[0] or floats < need[1]:
                # a hole below the missing register: often an uninitialised
                # read in the callee, sometimes an argument it ignores
                hole = (read & 0xFF) + 1 & (read & 0xFF)
                kind, want = "gap" if hole and floats >= need[1] else "reads", need
            elif ints < min(top[0], loose[0]) or floats < min(top[1], loose[1]):
                kind, want = "forwards", (min(top[0], loose[0]), min(top[1], loose[1]))
            elif args.verbose and (ints < top[0] or floats < top[1]):
                kind, want = "unused", top
            else:
                continue
            missing = max(want[0] - ints, 0) + max(want[1] - floats, 0)
            rows.append((("reads", "gap", "forwards", "unused").index(kind), -missing, rel, line, {
                "unit": rel, "line": line, "function": name, "kind": kind,
                "definition": is_def, "uses": uses[name],
                "declared": [ints, floats], "wanted": list(want),
                "defined": definition.get(name),
                "others": [[list(k), v] for k, v in others[name].most_common(4)]}))
    rows = [r[-1] for r in sorted(rows, key=lambda r: r[:-1])]
    kinds = Counter(r["kind"] for r in rows)
    print(f"{checked} declarations checked, {len(rows)} with missing parameters "
          f"({', '.join(f'{k} {v}' for k, v in kinds.items()) or 'none'}); counts are int+float")
    for r in rows[:args.top]:
        fmt = lambda c: f"{c[0]}+{c[1]}"
        print(f"{r['kind']:<8} {r['function']:<28} {r['unit']}:{r['line']} "
              f"{'defines' if r['definition'] else 'declares'} {fmt(r['declared'])}, "
              f"wants {fmt(r['wanted'])}"
              + (f", defined {fmt(r['defined'])}" if r["defined"] else "")
              + f", all {' '.join(f'{fmt(k)}x{v}' for k, v in r['others'])}")
    if args.json:
        Path(args.json).write_text(json.dumps(rows, indent=1) + "\n")
    return 0


def main():
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--top", type=int, default=40, help="functions in the report")
    ap.add_argument("--min-score", type=int, default=1)
    ap.add_argument("--unit", default=None, help="only units whose source contains this")
    ap.add_argument("--function", default=None, help="only this function (exact name)")
    ap.add_argument("--json", default=None, help="write the full report here")
    ap.add_argument("-v", "--verbose", action="store_true",
                    help="list every detail of the reported functions")
    ap.add_argument("--show-noise", action="store_true",
                    help="also score literal-pool and jump-table references")
    ap.add_argument("--since", metavar="REV", default=None,
                    help="only units whose source changed since this commit")
    ap.add_argument("--protos", action="store_true",
                    help="check prototypes for missing parameters instead")
    ap.add_argument("--all-units", action="store_true",
                    help="with --protos: Matching units too")
    args = ap.parse_args()
    if args.protos:
        return audit_protos(args)
    require_unit(args, [src for src, *_ in equivalent_units()])

    if not OBJDUMP.exists():
        raise SystemExit(f"missing {OBJDUMP}; run scripts/fetch_tools.sh")
    rows = []
    missing = []
    nfuncs = 0
    changed = changed_sources(args.since) if args.since else None
    skipped_since = 0
    for src, src_path, asm, obj in equivalent_units():
        if args.unit and args.unit not in src:
            continue
        if changed is not None and str(src_path.relative_to(ROOT)) not in changed:
            skipped_since += 1
            continue
        if not asm.exists() or not obj.exists():
            missing.append((src, "asm" if not asm.exists() else "object"))
            continue
        retail = parse_asm(asm)
        mine = parse_obj(obj)
        structs = parse_structs(src_path)
        for name, rinsns in retail.items():
            if args.function and name != args.function:
                continue
            if not rinsns:
                continue
            minsns = find_function(mine, name)
            if not minsns:
                rows.append({"unit": src, "function": name, "score": 999, "rank": 999,
                             "details": [["missing", "function is not in the object"]],
                             "retail_insns": len(rinsns), "object_insns": 0})
                continue
            nfuncs += 1
            score, details = audit_function(name, rinsns, minsns, mine,
                                            retail_all=retail, structs=structs,
                                            show_noise=args.show_noise)
            ratio = min(len(rinsns), len(minsns)) / max(len(rinsns), len(minsns))
            rows.append({"unit": src, "function": name, "score": score,
                         "rank": round(score * (0.3 + 0.7 * ratio), 1),
                         "details": [[str(k), v] for k, v in details],
                         "retail_insns": len(rinsns),
                         "object_insns": len(minsns)})

    rows.sort(key=lambda r: (-r["rank"], r["function"]))
    shown = [r for r in rows if r["score"] >= args.min_score][:args.top]
    print(f"{len(rows)} functions audited in {len({r['unit'] for r in rows})} units, "
          f"{sum(1 for r in rows if r['score'] == 0)} clean, "
          f"{sum(1 for r in rows if r['score'] > 0)} with a difference"
          + (f" ({skipped_since} units unchanged since {args.since} skipped)"
             if changed is not None else ""))
    if missing:
        print(f"{len(missing)} units skipped (no asm/object): "
              + ", ".join(s for s, _ in missing[:8]) + (" ..." if len(missing) > 8 else ""))
    print()
    for r in shown:
        print(f"{r['score']:>4}  {r['function']:<24} {r['unit']:<32} "
              f"{r['retail_insns']:>4}/{r['object_insns']:<4} insns")
        det = r["details"] if args.verbose else r["details"][:4]
        for _, msg in det:
            print(f"        {msg}")
    if args.json:
        Path(args.json).write_text(json.dumps(rows, indent=1) + "\n")
        print(f"\nwrote {args.json} ({len(rows)} rows)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
