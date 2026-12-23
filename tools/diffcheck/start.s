# diffcheck harness runtime: Linux/PPC entry, system calls, the call into the
# function under test, the external-call stub trampoline and the trial abort.

    .text
    .global _start
_start:
    lwz     3, 0(1)             # argc
    addi    4, 1, 4             # argv
    clrrwi  1, 1, 4
    li      0, 0
    stwu    0, -64(1)
    bl      main
    li      0, 1                # exit
    sc

# int sys(number, a, b, c, d, e): raw system call, -errno on failure
    .global sys
sys:
    mr      0, 3
    mr      3, 4
    mr      4, 5
    mr      5, 6
    mr      6, 7
    mr      7, 8
    li      8, 0                # sixth argument (mmap offset)
    sc
    bnslr
    neg     3, 3
    blr

# void call_fn(u32 entry, Regs* regs)
# Regs: gpr[32] (r0..r31 in), fpr[32] as doubles, out: r3 r4 f1 (in gpr/fpr)
    .global call_fn
    .global trial_abort
call_fn:
    stwu    1, -256(1)
    mflr    0
    stw     0, 260(1)
    stmw    13, 8(1)            # r13..r31: 76 bytes, to 84
    stfd    14, 88(1)
    stfd    15, 96(1)
    stfd    16, 104(1)
    stfd    17, 112(1)
    stfd    18, 120(1)
    stfd    19, 128(1)
    stfd    20, 136(1)
    stfd    21, 144(1)
    stfd    22, 152(1)
    stfd    23, 160(1)
    stfd    24, 168(1)
    stfd    25, 176(1)
    stfd    26, 184(1)
    stfd    27, 192(1)
    stfd    28, 200(1)
    stfd    29, 208(1)
    stfd    30, 216(1)
    stfd    31, 224(1)
    stw     2, 232(1)
    stw     4, 236(1)           # regs
    lis     5, g_harness_sp@ha
    stw     1, g_harness_sp@l(5)
    mtctr   3
    mr      31, 4
    # fpscr = 0
    lfd     0, 256(31)          # fpr[0] is 0.0 by contract
    mtfsf   0xff, 0
    lfd     1, 264(31)
    lfd     2, 272(31)
    lfd     3, 280(31)
    lfd     4, 288(31)
    lfd     5, 296(31)
    lfd     6, 304(31)
    lfd     7, 312(31)
    lfd     8, 320(31)
    lwz     1, 4(31)
    lwz     2, 8(31)
    lwz     13, 52(31)
    lwz     3, 12(31)
    lwz     4, 16(31)
    lwz     5, 20(31)
    lwz     6, 24(31)
    lwz     7, 28(31)
    lwz     8, 32(31)
    lwz     9, 36(31)
    lwz     10, 40(31)
    li      0, 0
    li      11, 0
    li      12, 0
    lwz     31, 124(31)
    bctrl
    lis     5, g_harness_sp@ha
    lwz     5, g_harness_sp@l(5)
    lwz     6, 236(5)           # regs
    stw     3, 12(6)
    stw     4, 16(6)
    stfd    1, 264(6)
    mr      1, 5
    li      3, 0
    b       call_fn_out
trial_abort:
    lis     5, g_harness_sp@ha
    lwz     1, g_harness_sp@l(5)
    li      3, 1
call_fn_out:
    lmw     13, 8(1)
    lfd     14, 88(1)
    lfd     15, 96(1)
    lfd     16, 104(1)
    lfd     17, 112(1)
    lfd     18, 120(1)
    lfd     19, 128(1)
    lfd     20, 136(1)
    lfd     21, 144(1)
    lfd     22, 152(1)
    lfd     23, 160(1)
    lfd     24, 168(1)
    lfd     25, 176(1)
    lfd     26, 184(1)
    lfd     27, 192(1)
    lfd     28, 200(1)
    lfd     29, 208(1)
    lfd     30, 216(1)
    lfd     31, 224(1)
    lwz     2, 232(1)
    lwz     0, 260(1)
    mtlr    0
    addi    1, 1, 256
    blr

# Stub trampoline: every external function of the image is
#   lis r12, stub_entry@h; ori r12, r12, stub_entry@l; mtctr r12; li r0, index; bctr
# stub_entry saves the argument registers into g_stub, runs stub_record on the
# harness stack and returns its result in r3/r4/f1.
    .global stub_entry
stub_entry:
    lis     12, g_stub@ha
    addi    12, 12, g_stub@l
    stw     0, 0(12)            # index
    mflr    0
    stw     0, 4(12)            # return address
    stw     1, 8(12)            # caller sp
    stw     3, 12(12)
    stw     4, 16(12)
    stw     5, 20(12)
    stw     6, 24(12)
    stw     7, 28(12)
    stw     8, 32(12)
    stw     9, 36(12)
    stw     10, 40(12)
    stw     2, 44(12)
    stw     13, 48(12)
    stfd    1, 56(12)
    stfd    2, 64(12)
    stfd    3, 72(12)
    stfd    4, 80(12)
    stfd    5, 88(12)
    stfd    6, 96(12)
    stfd    7, 104(12)
    stfd    8, 112(12)
    lis     11, g_harness_sp@ha
    lwz     1, g_harness_sp@l(11)
    stwu    1, -512(1)          # below call_fn's frame
    bl      stub_record
    lis     12, g_stub@ha
    addi    12, 12, g_stub@l
    lwz     1, 8(12)
    lwz     2, 44(12)
    lwz     13, 48(12)
    lwz     3, 120(12)          # results
    lwz     4, 124(12)
    lfd     1, 128(12)
    lwz     0, 4(12)
    mtlr    0
    # the other volatile registers would hold harness values: clear them so a
    # read of a register the callee left undefined is the same on both sides
    li      5, 0
    li      6, 0
    li      7, 0
    li      8, 0
    li      9, 0
    li      10, 0
    li      11, 0
    li      0, 0
    lfd     0, 136(12)
    fmr     2, 0
    fmr     3, 0
    fmr     4, 0
    fmr     5, 0
    fmr     6, 0
    fmr     7, 0
    fmr     8, 0
    fmr     9, 0
    fmr     10, 0
    fmr     11, 0
    fmr     12, 0
    fmr     13, 0
    li      12, 0
    blr

# CodeWarrior register save/restore helpers for the harness itself
.macro save from
    .global _savegpr_\from
_savegpr_\from:
    stw     \from, -4*(32-\from)(11)
.endm
.macro restore from
    .global _restgpr_\from
_restgpr_\from:
    lwz     \from, -4*(32-\from)(11)
.endm

    save 14
    save 15
    save 16
    save 17
    save 18
    save 19
    save 20
    save 21
    save 22
    save 23
    save 24
    save 25
    save 26
    save 27
    save 28
    save 29
    save 30
    save 31
    blr

    restore 14
    restore 15
    restore 16
    restore 17
    restore 18
    restore 19
    restore 20
    restore 21
    restore 22
    restore 23
    restore 24
    restore 25
    restore 26
    restore 27
    restore 28
    restore 29
    restore 30
    restore 31
    blr
