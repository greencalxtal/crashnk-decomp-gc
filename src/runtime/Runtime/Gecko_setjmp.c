// Runtime/Gecko_setjmp.c: CodeWarrior runtime setjmp/longjmp, .text
// 0x80007EAC..0x800080C0 (retail fn_80007EAC, fn_80007FB0). Register and
// paired-single saves have no C form, so both stay `asm` as in the library.

typedef struct jmp_buf_ {
    unsigned long pc;       // 0x000
    unsigned long cr;       // 0x004
    unsigned long sp;       // 0x008
    unsigned long rtoc;     // 0x00C
    unsigned long reserved; // 0x010
    unsigned long gprs[19]; // 0x014: r13-r31
    struct {
        double fpr;         // f14-f31, first single
        double ps;          // both singles (psq_st)
    } fp[18];               // 0x060
    double fpscr;           // 0x180
} jmp_buf_;

// clang-format off
asm int fn_80007EAC(register jmp_buf_* env)
{
    nofralloc
    mflr    r5
    mfcr    r6
    stw     r5, jmp_buf_.pc(env)
    stw     r6, jmp_buf_.cr(env)
    stw     r1, jmp_buf_.sp(env)
    stw     r2, jmp_buf_.rtoc(env)
    stmw    r13, jmp_buf_.gprs(env)
    mffs    fp0
    stfd    fp14, 0x60(env)
    addi    r4, env, 0x68
    psq_stx fp14, 0, r4, 0, 0
    stfd    fp15, 0x70(env)
    addi    r4, env, 0x78
    psq_stx fp15, 0, r4, 0, 0
    stfd    fp16, 0x80(env)
    addi    r4, env, 0x88
    psq_stx fp16, 0, r4, 0, 0
    stfd    fp17, 0x90(env)
    addi    r4, env, 0x98
    psq_stx fp17, 0, r4, 0, 0
    stfd    fp18, 0xA0(env)
    addi    r4, env, 0xA8
    psq_stx fp18, 0, r4, 0, 0
    stfd    fp19, 0xB0(env)
    addi    r4, env, 0xB8
    psq_stx fp19, 0, r4, 0, 0
    stfd    fp20, 0xC0(env)
    addi    r4, env, 0xC8
    psq_stx fp20, 0, r4, 0, 0
    stfd    fp21, 0xD0(env)
    addi    r4, env, 0xD8
    psq_stx fp21, 0, r4, 0, 0
    stfd    fp22, 0xE0(env)
    addi    r4, env, 0xE8
    psq_stx fp22, 0, r4, 0, 0
    stfd    fp23, 0xF0(env)
    addi    r4, env, 0xF8
    psq_stx fp23, 0, r4, 0, 0
    stfd    fp24, 0x100(env)
    addi    r4, env, 0x108
    psq_stx fp24, 0, r4, 0, 0
    stfd    fp25, 0x110(env)
    addi    r4, env, 0x118
    psq_stx fp25, 0, r4, 0, 0
    stfd    fp26, 0x120(env)
    addi    r4, env, 0x128
    psq_stx fp26, 0, r4, 0, 0
    stfd    fp27, 0x130(env)
    addi    r4, env, 0x138
    psq_stx fp27, 0, r4, 0, 0
    stfd    fp28, 0x140(env)
    addi    r4, env, 0x148
    psq_stx fp28, 0, r4, 0, 0
    stfd    fp29, 0x150(env)
    addi    r4, env, 0x158
    psq_stx fp29, 0, r4, 0, 0
    stfd    fp30, 0x160(env)
    addi    r4, env, 0x168
    psq_stx fp30, 0, r4, 0, 0
    stfd    fp31, 0x170(env)
    addi    r4, env, 0x178
    psq_stx fp31, 0, r4, 0, 0
    stfd    fp0, jmp_buf_.fpscr(env)
    li      r3, 0
    blr
}

asm void fn_80007FB0(register jmp_buf_* env, register int val)
{
    nofralloc
    lwz     r5, jmp_buf_.pc(env)
    lwz     r6, jmp_buf_.cr(env)
    mtlr    r5
    mtcrf   255, r6
    lwz     r1, jmp_buf_.sp(env)
    lwz     r2, jmp_buf_.rtoc(env)
    lmw     r13, jmp_buf_.gprs(env)
    lfd     fp14, 0x60(env)
    addi    r7, env, 0x68
    psq_lx  fp14, 0, r7, 0, 0
    lfd     fp15, 0x70(env)
    addi    r7, env, 0x78
    psq_lx  fp15, 0, r7, 0, 0
    lfd     fp16, 0x80(env)
    addi    r7, env, 0x88
    psq_lx  fp16, 0, r7, 0, 0
    lfd     fp17, 0x90(env)
    addi    r7, env, 0x98
    psq_lx  fp17, 0, r7, 0, 0
    lfd     fp18, 0xA0(env)
    addi    r7, env, 0xA8
    psq_lx  fp18, 0, r7, 0, 0
    lfd     fp19, 0xB0(env)
    addi    r7, env, 0xB8
    psq_lx  fp19, 0, r7, 0, 0
    lfd     fp20, 0xC0(env)
    addi    r7, env, 0xC8
    psq_lx  fp20, 0, r7, 0, 0
    lfd     fp21, 0xD0(env)
    addi    r7, env, 0xD8
    psq_lx  fp21, 0, r7, 0, 0
    lfd     fp22, 0xE0(env)
    addi    r7, env, 0xE8
    psq_lx  fp22, 0, r7, 0, 0
    lfd     fp23, 0xF0(env)
    addi    r7, env, 0xF8
    psq_lx  fp23, 0, r7, 0, 0
    lfd     fp24, 0x100(env)
    addi    r7, env, 0x108
    psq_lx  fp24, 0, r7, 0, 0
    lfd     fp25, 0x110(env)
    addi    r7, env, 0x118
    psq_lx  fp25, 0, r7, 0, 0
    lfd     fp26, 0x120(env)
    addi    r7, env, 0x128
    psq_lx  fp26, 0, r7, 0, 0
    lfd     fp27, 0x130(env)
    addi    r7, env, 0x138
    psq_lx  fp27, 0, r7, 0, 0
    lfd     fp28, 0x140(env)
    addi    r7, env, 0x148
    psq_lx  fp28, 0, r7, 0, 0
    lfd     fp29, 0x150(env)
    addi    r7, env, 0x158
    psq_lx  fp29, 0, r7, 0, 0
    lfd     fp30, 0x160(env)
    addi    r7, env, 0x168
    psq_lx  fp30, 0, r7, 0, 0
    lfd     fp31, 0x170(env)
    addi    r7, env, 0x178
    psq_lx  fp31, 0, r7, 0, 0
    lfd     fp0, jmp_buf_.fpscr(env)
    cmpwi   val, 0
    mr      r3, val
    mtfsf   255, fp0
    bnelr
    li      r3, 1
    blr
}
// clang-format on
