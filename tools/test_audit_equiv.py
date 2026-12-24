"""Self-check for audit_equiv constant comparison: run `python3 tools/test_audit_equiv.py`."""

import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import audit_equiv as a  # noqa: E402


def seq(*lines):
    return [a.Insn(mn, ops) for mn, ops in lines]


def main():
    # lis r3,0x8000 (retail) and lis r3,-32768 (ours) are the same 32-bit value
    retail = seq(("lis", "r3,0x8000"), ("bl", "OSGetTime"))
    ours = seq(("lis", "r3,-32768"), ("bl", "OSGetTime"))
    assert a.arg_constants(retail, 1)[0] == 0x80000000
    assert a.arg_constants(ours, 1)[0] == 0x80000000
    # negative li is the same value as its 32-bit spelling
    assert a.arg_constants(seq(("li", "r3,-1"), ("bl", "f")), 1)[0] == 0xFFFFFFFF
    assert a.arg_constants(seq(("li", "r3,-1"), ("bl", "f")), 1) == \
        a.arg_constants(seq(("li", "r3,0xffffffff"), ("bl", "f")), 1)
    # a genuinely different value still differs
    assert a.arg_constants(seq(("lis", "r3,0x8001"), ("bl", "f")), 1)[0] != 0x80000000
    print("audit_equiv constant self-check: ok")
    struct_self_check()
    split_addi_self_check()
    sda21_self_check()
    pooled_base_self_check()
    member_self_check()
    repeated_immediates_self_check()


def repeated_immediates_self_check():
    # ours has one extra leading pair: the mnemonic alignment shifts every pair
    def block(vals):
        return [x for v in vals for x in (("li", f"r4,{v}"), ("addi", f"r3,r31,{v + 8}"),
                                          ("bl", "f"))]
    retail = seq(*block(range(100, 140)))
    ours = seq(("li", "r4,7"), ("addi", "r3,r31,9"), *block(range(100, 140)))
    kinds = lambda d: [k for _, m in d[1] for k in (m.split(":")[0],) if "li" in k or "addi" in k]
    assert kinds(a.audit_function("fn", retail, ours)) == []
    # a real wrong constant in the middle is still reported
    wrong = seq(*block([*range(100, 120), 999, *range(121, 140)]))
    msgs = [m for _, m in a.audit_function("fn", retail, wrong)[1]]
    assert "aligned li: retail 0x78, ours 0x3e7" in msgs, msgs
    print("audit_equiv repeated immediates self-check: ok")


def member_self_check():
    funcs = {"readFile__9igIGBFileFPCc": 1, "__dt__Q23Gap4ListFv": 2,
             "get__1AFv": 3, "get__1BCFv": 4, "strstr__FPCcPCc": 5}
    assert a.find_function(funcs, "igIGBFile::readFile") == 1
    assert a.find_function(funcs, "readFile") == 1
    assert a.find_function(funcs, "Gap::List::~List") == 2
    assert a.find_function(funcs, "B::get") == 4
    assert a.find_function(funcs, "get") is None  # ambiguous
    assert a.find_function(funcs, "strstr") == 5
    assert a.operand_symbols("igIGBFile::readFile") == ["igIGBFile::readFile"]
    assert a.norm_call("igIGBFile::readFile") == a.norm_call("readFile__9igIGBFileFPCc")
    print("audit_equiv member name self-check: ok")


def sda21_self_check():
    # the digits of a symbol name before `(r0)` are not a displacement
    retail = seq(("lwz", "r0,lbl_802977A8@sda21(r0)"), ("stw", "r0,lbl_802977A8@sda21(r0)"))
    ours = seq(("lwz", "r0,0(0)"), ("stw", "r0,0(0)"))
    assert a.audit_function("fn", retail, ours) == (0, [])
    print("audit_equiv sda21 self-check: ok")


def pooled_base_self_check():
    # retail `first+0x84` is our `second+4` when second follows first
    syms = {"first": ("bss", 0x1000, 0x80), "second": ("bss", 0x1080, 0x80)}
    code = seq(("addi", "r27,r6,first@l"), ("addi", "r6,r27,132"), ("lwz", "r7,0(r6)"),
               ("add", "r4,r27,r0"), ("stw", "r7,128(r4)"), ("stw", "r7,4(r27)"))
    code[0].sym = "first"
    before = [i.ops for i in code]
    a.rebase_pooled(code, syms, set())  # ours pools too: leave retail alone
    assert [i.ops for i in code] == before, code
    a.rebase_pooled(code, syms, {"second"})
    assert [i.ops for i in code[1:]] == ["r6,r27,0x4", "r7,0(r6)", "r4,r27,r0",
                                         "r7,0x0(r4)", "r7,4(r27)"], code
    # a label reached from a branch does not inherit the pooled base of the
    # fall-through: the access after it keeps its own displacement
    code = seq(("addi", "r27,r6,first@l"), ("lwz", "r7,132(r27)"), ("lwz", "r8,132(r27)"))
    code[0].sym = "first"
    code[2].target = True
    a.rebase_pooled(code, syms, {"second"})
    assert [i.ops for i in code[1:]] == ["r7,0x4(r27)", "r8,132(r27)"], code
    print("audit_equiv pooled base self-check: ok")
    copy_as_mr_self_check()


def copy_as_mr_self_check():
    # retail copies with `addi rD,rS,0`, ours with `mr`: not an offset diff
    retail = seq(("addi", "r26,r4,0"), ("addi", "r0,r28,-1"))
    ours = seq(("mr", "r30,r4"), ("addi", "r0,r27,-1"))
    ours = [ours[1], ours[0]]
    assert a.audit_function("fn", retail[:1], ours) == (0, [])
    assert a.audit_function("fn", retail[:1], ours[:1])[0] > 0
    print("audit_equiv copy-as-mr self-check: ok")


def split_addi_self_check():
    # ours `addi r4,r3,sym@l; addi r4,r4,k` is retail's `addi r4,r31,k`
    def diffs(k):
        retail = seq(("addi", "r4,r31,176"), ("bl", "f"))
        ours = seq(("addi", "r4,r3,0"), ("addi", "r4,r4,%d" % k), ("bl", "f"))
        ours[0].relocs.append(("ADDR16_LO", "lbl"))
        _, details = a.audit_function("fn", retail, ours)
        return [msg for _, msg in details if msg.startswith("aligned addi")]

    assert diffs(176) == [], diffs(176)
    assert diffs(188) == ["aligned addi: retail 0xb0, ours 0xbc"], diffs(188)
    print("audit_equiv split addi self-check: ok")


def struct_self_check():
    # function-pointer members (and arrays of them) take 4 bytes each
    import tempfile
    src = ("struct DynArrayHdr {\n"
           "    void* data;\n"
           "    void (*dtor)(void*, s16);\n"
           "    s32 count;\n"
           "    void (*hooks[2])(int);\n"
           "    u32 cap;\n"
           "    void** items;\n"
           "};\n")
    with tempfile.TemporaryDirectory() as d:
        p = Path(d) / "s.cpp"
        p.write_text(src)
        fields = a.parse_structs(p)["DynArrayHdr"]
    assert fields == [(0, 4, "data"), (4, 4, "dtor"), (8, 4, "count"),
                      (12, 8, "hooks"), (20, 4, "cap"), (24, 4, "items")], fields
    with tempfile.TemporaryDirectory() as d:
        p = Path(d) / "m.cpp"
        p.write_text("struct B {\n    f32 m[3][4]; // 0x120\n    f32 n;\n};\n")
        assert a.parse_structs(p)["B"] == [(0x120, 48, "m"), (0x150, 4, "n")]
    # array counts written as constant expressions, incl. function-pointer arrays
    with tempfile.TemporaryDirectory() as d:
        p = Path(d) / "e.cpp"
        p.write_text("struct C {\n    u32 a; // 0x0\n"
                     "    u8 pad[0x160 - 0x14C]; // 0x14C\n"
                     "    u32 b;\n    void (*hk[2 * 3])(int);\n};\n")
        assert a.parse_structs(p)["C"] == [(0, 4, "a"), (0x14C, 20, "pad"),
                                           (0x160, 4, "b"), (0x164, 24, "hk")], \
            a.parse_structs(p)["C"]
    # nested struct members take the inner struct's size (10 bytes: u8 + 4 x u16,
    # aligned to 2), arrays of them multiply, and `u16 a, b;` gives two fields
    with tempfile.TemporaryDirectory() as d:
        p = Path(d) / "n.cpp"
        p.write_text("struct N {\n    u8 index;\n    u16 red, green, blue, gray;\n};\n"
                     "struct O {\n    u8 pad[2]; // 0x0\n    N c; // 0x2\n"
                     "    N pair[2]; // 0x10\n    u32 tail; // 0x24\n};\n")
        fields = a.parse_structs(p)
        assert len(fields["N"]) == 5, fields["N"]
        assert fields["O"] == [(0, 2, "pad"), (2, 10, "c"), (0x10, 20, "pair"),
                               (0x24, 4, "tail")], fields["O"]
    assert a.const_int("0x160 - 0x14C") == 20 and a.const_int("(1 << 4) + 2") == 18
    assert a.const_int("1 / 0") is None and a.const_int("sizeof(x)") is None
    assert a.operand_symbols('r3, "@stringBase0"@ha') == []
    assert a.operand_symbols('r3, "foo"@ha') == ["foo"]
    print("audit_equiv struct self-check: ok")
    equivalent_calls_self_check()
    branch_target_self_check()


def branch_target_self_check():
    # li r5,1 then a label: the label is also reached from elsewhere, so r5 is
    # not 1 there and the load keeps its own displacement
    insns = seq(("li", "r5,0x1"), ("lbz", "r4,0x18(r5)"))
    assert a.effective_disps(insns)[1][1] == 0x19
    insns = seq(("li", "r5,0x1"), ("lbz", "r4,0x18(r5)"))
    insns[1].target = True
    assert a.effective_disps(insns)[1][1] == 0x18
    # the asm parser marks the instruction after a label that a branch names
    import tempfile
    asm = (".fn f, global\n"
           "/* 00000000 00000000  38 A0 00 01 */\tli r5, 0x1\n"
           "/* 00000004 00000000  40 82 00 08 */\tbne .L_0000000C\n"
           "/* 00000008 00000000  88 85 00 18 */\tlbz r4, 0x18(r5)\n"
           ".L_0000000C:\n"
           "/* 0000000C 00000000  88 85 00 18 */\tlbz r4, 0x18(r5)\n"
           ".L_00000010:\n"
           "/* 00000010 00000000  88 85 00 18 */\tlbz r4, 0x18(r5)\n"
           ".endfn f\n")
    with tempfile.TemporaryDirectory() as d:
        path = Path(d) / "f.s"
        path.write_text(asm)
        body = a.parse_asm(path)["f"]
    # the jump-table label .L_00000010 has no branch to it: not a target
    assert [i.target for i in body] == [False, False, False, True, False], \
        [i.target for i in body]
    assert a.effective_disps(body)[2][1] == 0x19
    assert a.effective_disps(body)[3][1] == 0x18
    # const_env (call arguments) and addi_offsets (vtable slots) reset too
    code = (("li", "r3,0x1"), ("addi", "r4,r3,4"), ("bl", "f"))
    insns = seq(*code)
    assert a.arg_constants(insns, 2)[:2] == (1, 5)
    assert a.addi_offsets(insns) == [1, 5, None]
    insns[1].target = True
    assert a.arg_constants(insns, 2)[:2] == (None, None)
    assert a.addi_offsets(insns) == [1, 4, None]
    insns = seq(*code)
    insns[2].target = True  # the call itself is branched to
    assert a.arg_constants(insns, 2)[:2] == (None, None)
    print("audit_equiv branch target self-check: ok")
    all_unknown_call_self_check()


def all_unknown_call_self_check():
    # retail `li r3,0x11; bl f` against ours: an all-unknown `bl f` (r3 loaded
    # from memory) and `li r3,0x6; bl f`. The unknown call explains retail's
    # constant, so only a real contradiction would be reported.
    retail = seq(("li", "r3,0x11"), ("bl", "f"))
    retail[1].call = "f"
    mine = seq(("lwz", "r3,0(r4)"), ("bl", "f"), ("li", "r3,0x6"), ("bl", "f"))
    mine[1].call = mine[3].call = "f"
    _, details = a.audit_function("fn", retail, mine)
    assert [m for _, m in details if "arg0" in m] == [], details
    # without the unknown call, retail's constant really contradicts ours
    _, details = a.audit_function("fn", retail, mine[2:])
    assert [m for _, m in details if "arg0" in m], details
    print("audit_equiv all-unknown call self-check: ok")


def equivalent_calls_self_check():
    # keyword options after the name (cflags lists with nested parens) must not
    # hide the call or its src_dir
    cfg = ('Equivalent("rel/a.cpp"),\n'
           'Equivalent("rel/rel_270648.cpp", cflags=[*f, "-use_lmw_stmw on"]),\n'
           'Equivalent("runtime/P.c", cflags=[x for x in y if x not in ("-str","r")]),\n'
           'Equivalent("auto/tu_2a88b8.cpp", src_dir="src/rel", cflags=f),\n'
           'Equivalent("ig/b.cpp", src_dir="src/ig"),\n')
    assert list(a.equivalent_calls(cfg)) == [
        ("rel/a.cpp", ""), ("rel/rel_270648.cpp", ""), ("runtime/P.c", ""),
        ("auto/tu_2a88b8.cpp", "src/rel"), ("ig/b.cpp", "src/ig")]
    print("audit_equiv Equivalent-call self-check: ok")
    instr_align_member_self_check()


def instr_align_member_self_check():
    # retail Class::method finds the mangled object function in ai_instr_align too
    import ai_instr_align as ia
    text = ("\n00000000 <readFile__9igIGBFileFv>:\n"
            "   0:\t4e 80 00 20 \tblr\n\n")
    assert len(ia.parse_objdump_function(text, "igIGBFile::readFile")) == 1
    assert len(ia.parse_objdump_function(text, "readFile")) == 1
    assert ia.parse_objdump_function(text, "igIGBFile::writeFile") == []
    print("ai_instr_align Class::method self-check: ok")


def unit_filter_self_check():
    # --unit matching no Equivalent unit must fail, not print a clean 0-function audit
    import subprocess
    class Args:
        unit = "rel/auto/no_such_unit.cpp"
    try:
        a.require_unit(Args, ["auto/tu_2a88b8.cpp"])
    except SystemExit as e:
        assert "matches no Equivalent unit" in str(e)
    else:
        raise AssertionError("require_unit accepted a unit that matches nothing")
    Args.unit = "tu_2a88b8"
    a.require_unit(Args, ["auto/tu_2a88b8.cpp"])
    r = subprocess.run([sys.executable, str(Path(__file__).resolve().parent / "audit_equiv.py"),
                        "--unit", "rel/auto/no_such_unit.cpp"], capture_output=True, text=True)
    assert r.returncode != 0 and "matches no Equivalent unit" in r.stderr, r
    print("audit_equiv --unit filter self-check: ok")


def vtable_far_mtctr_self_check():
    # argument setup between mtctr and bctrl must not hide the slot load
    insns = [a.Insn("lwz", "r12, 0x20(r29)"), a.Insn("mtctr", "r12")]
    insns += [a.Insn("mr", "r20, r8") for _ in range(10)] + [a.Insn("bctrl", "")]
    assert a.vtable_slots(insns) == [0x20] and insns[0].vslot
    print("audit_equiv far mtctr self-check: ok")


def variadic_base_reg_self_check():
    # retail keeps a global's address in r7 to load r3; ours uses another register
    def diffs(*setup):
        retail = seq(("addi", "r7,r4,0"), ("lwz", "r3,4(r7)"), *setup, ("bl", "f"))
        ours = seq(("lwz", "r3,4(r3)"), ("bl", "f"))
        retail[-1].call = ours[-1].call = "f"
        return a.arg_reg_diffs(retail, ours)

    params, a.callee_params = a.callee_params, lambda name: set(range(4, 11))
    try:
        assert diffs(("crclr", "cr1eq")) == []
        assert diffs()  # not variadic: it may be a pointer argument
        assert diffs(("mr", "r0,r7"), ("crclr", "cr1eq"))  # also read as a value
    finally:
        a.callee_params = params
    print("audit_equiv variadic base register self-check: ok")


if __name__ == "__main__":
    variadic_base_reg_self_check()
    vtable_far_mtctr_self_check()
    main()
    unit_filter_self_check()
