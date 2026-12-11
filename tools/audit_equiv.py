#!/usr/bin/env python3
"""Audit Equivalent units against retail, because they are not runtime tested.

For every `Equivalent(...)` unit in configure.py this pairs the retail
disassembly (dtk asm) with the compiled object (already built in
build/GCNE7D/src/) and compares, per function:

  - the multiset of call targets,
  - the referenced data symbols,
  - load/store displacements off non-stack registers,
  - constants loaded into argument registers before a call.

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

Run `python3 configure.py && ninja` first: the equivalent objects and the asm
must be current.
"""

import argparse
import json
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
    "disp_diff": 5,
    "li_diff": 3,
    "addi_diff": 2,
    "cmp_diff": 2,
    "const_arg_diff": 4,
    "call_missing": 4,
    "call_extra": 2,
    "data_missing": 4,
    "data_extra": 2,
    "disp_missing": 1,
    "disp_extra": 1,
}

REG = re.compile(r"^(?:[rf]|cr|vs|vr)\d+$")
IMM = re.compile(r"^-?(?:0x[0-9a-fA-F]+|\d+)$")
MEM = re.compile(r"(-?(?:0x[0-9a-fA-F]+|\d+))\(r(\d+)\)")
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


class Insn:
    __slots__ = ("mnem", "ops", "sym", "call", "relocs", "eff", "vslot")

    def __init__(self, mnem, ops):
        self.mnem = mnem
        self.ops = ops
        self.sym = None
        self.call = None
        self.relocs = []
        self.eff = None
        self.vslot = False

    @property
    def token(self):
        mnem = base_mnemonic(self.mnem)
        m = MEM.search(self.ops)
        if m and mnem in LOADS | STORES:
            # memory accesses align on their displacement: an unrolled run is
            # left over instead of pairing with the loop's single load.
            return f"{mnem}:{int(m[1], 0):#x}"
        return mnem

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
    parts = s.split("__")
    if len(parts) > 1:
        return (parts[0] or "__" + parts[1])
    return s


def operand_symbols(ops):
    out = []
    for tok in re.findall(r"(?<![\w$.])[A-Za-z_.$][\w$.]*(?:@\w+)?", ops):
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


def parse_asm(path):
    funcs = {}
    cur = None
    for line in path.read_text(errors="ignore").splitlines():
        if m := re.match(r"\.fn (\S+?)(?:,|$)", line):
            cur = funcs.setdefault(m[1], [])
            continue
        if line.startswith(".endfn"):
            cur = None
            continue
        if cur is None:
            continue
        m = re.match(r"\s*/\*[^*]*\*/\s*(.*)", line)
        if not m:
            continue
        text = m[1].strip()
        if not text or LABEL.match(text) or text.startswith("."):
            continue
        parts = text.split(None, 1)
        ins = Insn(parts[0], parts[1] if len(parts) > 1 else "")
        for s in operand_symbols(ins.ops):
            if base_mnemonic(ins.mnem) in CALLS and not ins.call:
                ins.call = s
            else:
                ins.sym = ins.sym or s
        cur.append(ins)
    return funcs


def parse_obj(path):
    out = subprocess.run([str(OBJDUMP), "-dr", str(path)],
                         capture_output=True, text=True).stdout
    funcs = {}
    cur = None
    by_addr = {}
    for line in out.splitlines():
        if m := re.match(r"^([0-9a-f]+) <(\S+)>:$", line):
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
    return funcs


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
    ta = [i.token for i in a]
    tb = [i.token for i in b]
    sm = SequenceMatcher(None, ta, tb, autojunk=False)
    pairs = []
    blocks = []
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag == "equal":
            pairs += [(a[i1 + k], b[j1 + k]) for k in range(i2 - i1)]
        else:
            blocks.append((a[i1:i2], b[j1:j2]))

    # Scheduling moves an instruction out of LCS order (retail keeps a load
    # before a store, ours after): pair the leftovers with the same token
    # first, so a reordered instruction is not read as a different one.
    left_a = [(k, ins) for k, (la, _) in enumerate(blocks) for ins in la]
    left_b = [(k, ins) for k, (_, lb) in enumerate(blocks) for ins in lb]
    by_token_b = {}
    for idx, (_, ins) in enumerate(left_b):
        by_token_b.setdefault(ins.token, []).append(idx)
    used_b = set()
    still_a = []
    for k, ins in left_a:
        # only a memory token carries more than the mnemonic: for the rest an
        # "exact" pair would just be two `li`s of different regions
        pool = by_token_b.get(ins.token) if ":" in ins.token else None
        if pool:
            idx = pool.pop(0)
            used_b.add(idx)
            pairs.append((ins, left_b[idx][1]))
        else:
            still_a.append((k, ins))
    still_b = [(k, ins) for idx, (k, ins) in enumerate(left_b) if idx not in used_b]

    # The rest pairs inside its own replaced block, per mnemonic in order:
    # pairing across distant blocks invents differences between unrelated
    # regions (one switch body against another).
    for k in range(len(blocks)):
        by_mnem_a, by_mnem_b = {}, {}
        for kk, ins in still_a:
            if kk == k:
                by_mnem_a.setdefault(base_mnemonic(ins.mnem), []).append(ins)
        for kk, ins in still_b:
            if kk == k:
                by_mnem_b.setdefault(base_mnemonic(ins.mnem), []).append(ins)
        for mnem, la in by_mnem_a.items():
            pairs += list(zip(la, by_mnem_b.get(mnem, [])))
    return pairs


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
    return env


def arg_constants(insns, idx):
    env = const_env(insns, idx)
    return tuple(env.get(r) for r in range(3, 11))


def effective_disps(insns):
    """Per instruction: (mnemonic, effective displacement) of a memory access.

    Tracks `addi rD, rS, k` chains, so `addi r4, r3, -8; lwz r0, 0(r4)` and
    `lwz r0, -8(r3)` compare equal: indexed and displaced addressing of the
    same address is a harmless compiler difference."""
    env = {}
    out = []
    for ins in insns:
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
        for j in range(i - 1, max(-1, i - 8), -1):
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
        for j in range(j_ctr - 1, max(-1, j_ctr - 8), -1):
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


def inline_span(body, mine):
    """(start, end) of the inlined copy of `body` in `mine`, or None.

    mwcc inlines a small function of the same TU (a destructor, an accessor)
    while retail kept the call: the body's mnemonic sequence then appears
    inside ours. 80 % of the body's instructions must line up, so a
    coincidental shape does not count.
    """
    if not body or len(body) < 6 or len(mine) < len(body):
        return None
    ft = [base_mnemonic(i.mnem) for i in body]
    xt = [base_mnemonic(i.mnem) for i in mine]
    sm = SequenceMatcher(None, ft, xt, autojunk=False)
    blocks = [b for b in sm.get_matching_blocks() if b.size]
    if not blocks or sum(b.size for b in blocks) < 0.8 * len(ft):
        return None
    return blocks[0].b, blocks[-1].b + blocks[-1].size


def audit_function(name, retail, mine, mine_all=None):
    score = 0
    details = []

    def add(kind, msg):
        nonlocal score
        score += WEIGHTS[kind]
        details.append((WEIGHTS[kind], msg))

    # Ours inlined a callee that retail kept as a call (mwcc inlines small
    # functions of the same TU): that call is not missing and its callees are
    # not a mis-alignment. Only functions of our own object can be inlined.
    inlined = {}
    if mine_all:
        by_norm = {}
        for sym, body in mine_all.items():
            by_norm.setdefault(norm_call(sym), body)
        for c in sorted({norm_call(i.call) for i in retail if i.call}
                        - {norm_call(i.call) for i in mine if i.call}):
            body = by_norm.get(c)
            if inline_span(body, mine) is not None:
                inlined[c] = {norm_call(i.call) for i in body if i.call}

    # Call names are compared by base name, and only the retail-only
    # direction is scored: ours-only calls are retail's inlined copies or an
    # MSL alias, a known false positive.
    rcalls = Counter(norm_call(i.call) for i in retail if i.call and not IGNORE_CALL.match(i.call))
    mcalls = Counter(norm_call(i.call) for i in mine if i.call and not IGNORE_CALL.match(i.call))
    for c in sorted(set(rcalls) - set(mcalls)):
        if c in inlined:
            continue
        add("call_missing", f"retail calls {c} x{rcalls[c]}, ours never")

    rdata = Counter(i.sym for i in retail if i.sym)
    mdata = Counter(i.sym for i in mine if i.sym)
    for s in sorted(set(rdata) - set(mdata)):
        add("data_missing", f"retail references {s} x{rdata[s]}, ours never")

    rslots = set(vtable_slots(retail))
    mslots = set(vtable_slots(mine))
    for r in sorted(rslots - mslots):
        add("vtable_diff", f"virtual call slot: retail {r:#x}, ours never")

    reff = effective_disps(retail)
    meff = effective_disps(mine)
    # a method-pointer load is compared by the vtable check, not as a field
    rdisp = Counter((m[0], m[1]) for ins, m in zip(retail, reff)
                    if m and not ins.vslot and m[2] not in (1, 13))
    mdisp = Counter((m[0], m[1]) for ins, m in zip(mine, meff)
                    if m and not ins.vslot and m[2] not in (1, 13))
    for d in sorted(set(rdisp) - set(mdisp)):
        add("disp_missing", f"retail accesses {d[0]} {d[1]:#x} off a non-stack base, ours never")

    rconst = Counter()
    mconst = Counter()
    for i, ins in enumerate(retail):
        if ins.call and not IGNORE_CALL.match(ins.call):
            args = arg_constants(retail, i)
            if any(a is not None for a in args):
                rconst[(norm_call(ins.call), args)] += 1
    for i, ins in enumerate(mine):
        if ins.call and not IGNORE_CALL.match(ins.call):
            args = arg_constants(mine, i)
            if any(a is not None for a in args):
                mconst[(norm_call(ins.call), args)] += 1
    for key in sorted(set(rconst) - set(mconst), key=str):
        # only report a constant mismatch when ours calls the same target and
        # both sides know the value of an argument register that differs; a
        # call we never make is already scored, and a register ours computes
        # (None) cannot contradict retail's constant.
        same_target = [k for k in mconst if k[0] == key[0]]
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

    same_calls = rcalls == mcalls
    for r, m in align_with_leftovers(retail, mine):
        if r.call and m.call and norm_call(r.call) != norm_call(m.call) \
                and not IGNORE_CALL.match(r.call) and not IGNORE_CALL.match(m.call):
            if same_calls or norm_call(m.call) in inlined.get(norm_call(r.call), ()):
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
        if mnem == "li":
            ri, mi = immediate(r.ops), immediate(m.ops)
            if ri is not None and mi is not None and ri != mi:
                add("li_diff", f"aligned li: retail {ri:#x}, ours {mi:#x}")
        elif mnem in ("addi", "subi", "addic"):
            regs = registers(r.ops) + registers(m.ops)
            if 1 not in regs:
                ri, mi = immediate(r.ops), immediate(m.ops)
                if ri is not None and mi is not None and ri != mi:
                    add("addi_diff", f"aligned {r.mnem}: retail {ri:#x}, ours {mi:#x}")
        elif mnem in ("cmpwi", "cmplwi", "cmpw", "cmplw"):
            ri, mi = immediate(r.ops), immediate(m.ops)
            if ri is not None and mi is not None and ri != mi:
                add("cmp_diff", f"aligned {r.mnem}: retail {ri:#x}, ours {mi:#x}")

    details.sort(key=lambda d: -d[0])
    return score, details


def fmt_args(args):
    return ", ".join("?" if a is None else hex(a) for a in args)


def equivalent_units():
    text = CONFIGURE.read_text()
    out = []
    for m in re.finditer(r'Equivalent\("([^"]+)"\)', text):
        src = m[1]
        stem = re.sub(r"\.(?:cpp|c|cp)$", "", src)
        if src.startswith("rel/"):
            asm = REL_ASM / (stem + ".s")
        else:
            asm = ASM / (stem + ".s")
        obj = OBJ / (stem + ".o")
        out.append((src, asm, obj))
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--top", type=int, default=40, help="functions in the report")
    ap.add_argument("--min-score", type=int, default=1)
    ap.add_argument("--unit", default=None, help="only units whose source contains this")
    ap.add_argument("--function", default=None, help="only this function (exact name)")
    ap.add_argument("--json", default=None, help="write the full report here")
    ap.add_argument("-v", "--verbose", action="store_true",
                    help="list every detail of the reported functions")
    args = ap.parse_args()

    if not OBJDUMP.exists():
        raise SystemExit(f"missing {OBJDUMP}; run scripts/fetch_tools.sh")
    rows = []
    missing = []
    nfuncs = 0
    for src, asm, obj in equivalent_units():
        if args.unit and args.unit not in src:
            continue
        if not asm.exists() or not obj.exists():
            missing.append((src, "asm" if not asm.exists() else "object"))
            continue
        retail = parse_asm(asm)
        mine = parse_obj(obj)
        for name, rinsns in retail.items():
            if args.function and name != args.function:
                continue
            if not rinsns:
                continue
            minsns = mine.get(name)
            if not minsns:
                rows.append({"unit": src, "function": name, "score": 999, "rank": 999,
                             "details": [["missing", "function is not in the object"]],
                             "retail_insns": len(rinsns), "object_insns": 0})
                continue
            nfuncs += 1
            score, details = audit_function(name, rinsns, minsns, mine)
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
          f"{sum(1 for r in rows if r['score'] > 0)} with a difference")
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
