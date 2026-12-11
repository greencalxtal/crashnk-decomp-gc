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
    "access_diff": 8,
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
    __slots__ = ("mnem", "ops", "sym", "call", "relocs", "eff")

    def __init__(self, mnem, ops):
        self.mnem = mnem
        self.ops = ops
        self.sym = None
        self.call = None
        self.relocs = []
        self.eff = None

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
    left_a, left_b = [], []
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag == "equal":
            pairs += [(a[i1 + k], b[j1 + k]) for k in range(i2 - i1)]
        else:
            left_a += a[i1:i2]
            left_b += b[j1:j2]
    by_mnem_a, by_mnem_b = {}, {}
    for ins in left_a:
        by_mnem_a.setdefault(base_mnemonic(ins.mnem), []).append(ins)
    for ins in left_b:
        by_mnem_b.setdefault(base_mnemonic(ins.mnem), []).append(ins)
    for mnem, la in by_mnem_a.items():
        lb = by_mnem_b.get(mnem, [])
        pairs += list(zip(la, lb))
    return pairs


def const_env(insns, upto, lookback=12):
    env = {}
    for ins in insns[max(0, upto - lookback):upto]:
        mnem = base_mnemonic(ins.mnem)
        d = first_reg(ins.ops)
        if d is None:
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


def vtable_slots(insns):
    """Slot offset of every virtual/indirect call, in order.

    A call is `lwz rN, off(rM)` (the method pointer) into the register moved
    to ctr, then `mtctr rN`, then `bctrl`. The offset is the vtable slot (or
    the function-pointer field): a wrong slot calls a different function even
    when the rest of the code looks right.
    """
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
                m = MEM.search(prev.ops)
                if m:
                    slots.append(int(m[1], 0))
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


def audit_function(name, retail, mine):
    score = 0
    details = []

    def add(kind, msg):
        nonlocal score
        score += WEIGHTS[kind]
        details.append((WEIGHTS[kind], msg))

    rcalls = Counter(i.call for i in retail if i.call and not IGNORE_CALL.match(i.call))
    mcalls = Counter(i.call for i in mine if i.call and not IGNORE_CALL.match(i.call))
    for c in sorted(set(rcalls) - set(mcalls)):
        add("call_missing", f"retail calls {c} x{rcalls[c]}, ours never")
    for c in sorted(set(mcalls) - set(rcalls)):
        add("call_extra", f"ours calls {c} x{mcalls[c]}, retail never")

    rdata = Counter(i.sym for i in retail if i.sym)
    mdata = Counter(i.sym for i in mine if i.sym)
    for s in sorted(set(rdata) - set(mdata)):
        add("data_missing", f"retail references {s} x{rdata[s]}, ours never")
    for s in sorted(set(mdata) - set(rdata)):
        add("data_extra", f"ours references {s} x{mdata[s]}, retail never")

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
    for r in sorted(rslots - mslots):
        add("vtable_diff", f"virtual call slot: retail {r:#x}, ours never")
    for m in sorted(mslots - rslots):
        add("vtable_diff", f"virtual call slot: retail never, ours {m:#x}")

    reff = effective_disps(retail)
    meff = effective_disps(mine)
    rdisp = Counter((m[0], m[1]) for m in reff if m and m[2] not in (1, 13))
    mdisp = Counter((m[0], m[1]) for m in meff if m and m[2] not in (1, 13))
    for d in sorted(set(rdisp) - set(mdisp)):
        add("disp_missing", f"retail accesses {d[0]} {d[1]:#x} off a non-stack base, ours never")
    for d in sorted(set(mdisp) - set(rdisp)):
        add("disp_extra", f"ours accesses {d[0]} {d[1]:#x} off a non-stack base, retail never")

    rconst = Counter()
    mconst = Counter()
    for i, ins in enumerate(retail):
        if ins.call and not IGNORE_CALL.match(ins.call):
            args = arg_constants(retail, i)
            if any(a is not None for a in args):
                rconst[(ins.call, args)] += 1
    for i, ins in enumerate(mine):
        if ins.call and not IGNORE_CALL.match(ins.call):
            args = arg_constants(mine, i)
            if any(a is not None for a in args):
                mconst[(ins.call, args)] += 1
    for key in sorted(set(rconst) - set(mconst), key=str):
        # only report a constant mismatch when ours calls the same target with
        # a different constant tuple; a call we never make is already scored.
        same_target = [k for k in mconst if k[0] == key[0]]
        if same_target:
            add("const_arg_diff",
                f"retail {key[0]}({fmt_args(key[1])}) x{rconst[key]}, ours " +
                ", ".join(f"({fmt_args(k[1])})" for k in same_target[:2]))

    for r, m in align_with_leftovers(retail, mine):
        if r.call and m.call and r.call != m.call \
                and not IGNORE_CALL.match(r.call) and not IGNORE_CALL.match(m.call):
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
            score, details = audit_function(name, rinsns, minsns)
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
