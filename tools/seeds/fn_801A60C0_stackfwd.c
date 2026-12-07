// F2 seed (round 5): fn_801A60C0, DOL .text:0x801A60C0, size 0x64.
//
// python3 scripts/mwcc_sweep.py --source tools/seeds/fn_801A60C0_stackfwd.c \
//     --section .text --offset 0x1A0740 --size 0x64
//
// Retail shape (build/GCNE7D/asm/auto_03_80140E78_text.s): a pure
// stack-argument forwarding wrapper. 8 register args (r3..r10) pass through
// untouched; 3 stack args are read from the caller's parameter area and
// re-stored into the callee's parameter area in each branch arm:
//   lwz r31, 0x28(r1)  (slot 1, word arg; frame is 0x20)
//   lha r12, 0x2e(r1)  (slot 2, short arg read at slot+2)
//   lha r11, 0x32(r1)  (slot 3, short arg read at slot+2)
// then per branch: stw r31, 0x8(r1); stw r12, 0xc(r1); stw r11, 0x10(r1)
// before `bl fn_801A6124` / `bl fn_801A6384` (branch on global word
// lbl_80261720, .bss:0x80261720, == 0).
//
// ABI facts established with probes (build/f2/abi_probe2.c):
//   - every stack scalar is stored sign-extended as a full word in its
//     4-byte slot; a `short` stack arg is read back with `lha` at slot+2
//     and re-stored with `stw` when forwarded;
//   - a by-value struct NEVER occupies the parameter slots in place: it is
//     passed as a hidden pointer to a caller-made copy (which is why the
//     earlier hypothesis of a 12-byte struct arg here was wrong - the
//     callee's `lwz 0x48(r1)` + `lha 0x4e/0x52(r1)` pattern is exactly
//     {void*, short, short} scalars, not struct members).
//
// Status: 20/25 words in 1.3-2.7 (ties). The 5 remaining words are a
// pre-branch scheduling difference (retail keeps `stw r31, 0x1c(r1)` and
// the global load/compare ahead of the two lha loads; every 2.x compile
// hoists `lha r12, 0x2e(r1)` between the prologue stores instead). All
// source variants tried (branch polarity, early return, local condition
// copy, int/short retypes) produce the same schedule, so the retail shape
// is still unexplained - useful as a flags/shape probe, not a version
// discriminator. Scheduling details reproduced: `lis r11, lbl@ha` hoisted
// above the LR and r31 saves; slot-1 word read before the two lha loads;
// outgoing stores duplicated in both arms.

extern int lbl_80261720;
extern void fn_801A6124(int, int, int, int, int, int, int, int, void*, short, short);
extern void fn_801A6384(int, int, int, int, int, int, int, int, void*, short, short);

void fn_801A60C0(int a1, int a2, int a3, int a4, int a5, int a6, int a7,
                 int a8, void* p, short x, short y) {
    if (lbl_80261720 == 0)
        fn_801A6124(a1, a2, a3, a4, a5, a6, a7, a8, p, x, y);
    else
        fn_801A6384(a1, a2, a3, a4, a5, a6, a7, a8, p, x, y);
}
