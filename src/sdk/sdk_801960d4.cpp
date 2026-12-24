// sdk unit .text 0x801960D4-0x80196664
// Virtual memory library: the DSI/ISI exception hooks (hand-written asm in
// retail).

#include <dolphin/os.h>

extern "C" {

extern void (*lbl_802979F4)(u32 addr);
extern s32 lbl_802979F8;
extern u32 lbl_802979FC;
extern u32 lbl_80297A00;

extern void OSLoadContext(OSContext* context);
void fn_8019608C(u32 msr, u32 sdr1);
void fn_80196250(void);
void fn_80196394(OSContext* context, u32 addr);
void fn_801963F8(void);
void fn_80196538(OSContext* context);

#define VECTOR_DSI ((u32*)0x80000300)
#define VECTOR_ISI ((u32*)0x80000400)
// Words of the two handlers that hold the replaced instruction and the branch back.
#define DSI_ORIG ((u32*)((u8*)fn_80196250 + 0xEC))
#define DSI_BACK ((u32*)((u8*)fn_80196250 + 0xF0))
#define ISI_ORIG ((u32*)((u8*)fn_801963F8 + 0xEC))
#define ISI_BACK ((u32*)((u8*)fn_801963F8 + 0xF0))

#define BRANCH(from, to) (0x48000000 | (((u32)(to) - (u32)(from)) & 0x03FFFFFF))

static inline void FlushCode(register u32* p) {
    DCFlushRangeNoSync(p, 4);
    asm {
        sync
        isync
        icbi r0, p
    }
}

void fn_801960D4(void) {
    u32 old;

    old = *VECTOR_DSI;
    *VECTOR_DSI = BRANCH(0x80000300, fn_80196250);
    FlushCode(VECTOR_DSI);
    *DSI_ORIG = old;
    FlushCode(DSI_ORIG);
    *DSI_BACK = BRANCH(DSI_BACK, (u32)VECTOR_DSI + 4);
    FlushCode(DSI_BACK);

    old = *VECTOR_ISI;
    *VECTOR_ISI = BRANCH(0x80000400, fn_801963F8);
    FlushCode(VECTOR_ISI);
    *ISI_ORIG = old;
    FlushCode(ISI_ORIG);
    *ISI_BACK = BRANCH(ISI_BACK, (u32)VECTOR_ISI + 4);
    FlushCode(ISI_BACK);
}

asm void fn_80196250(void) {
    nofralloc
    mtsprg 0, r4
    mtsprg 1, r5
    mtsprg 2, r6
    mfcr r4
    mtsprg 3, r4
    mfdar r5
    li r6, 0x7e
    slwi r6, r6, 24
    cmplw r5, r6
    blt original
    mfdar r5
    li r6, 0x80
    slwi r6, r6, 24
    cmplw r5, r6
    bge original
    mfdsisr r5
    rlwinm r6, r5, 0, 1, 1
    cmplwi r6, 0
    beq original
    mfsprg r4, 3
    mtcrf 255, r4
    mfsprg r4, 0
    mfsprg r5, 1
    mfsprg r6, 2
    mtsprg 0, r4
    lwz r4, 0xc0(r0)
    stw r3, 0xc(r4)
    mfsprg r3, 0
    stw r3, 0x10(r4)
    stw r5, 0x14(r4)
    lhz r3, 0x1a2(r4)
    ori r3, r3, 2
    sth r3, 0x1a2(r4)
    mfcr r3
    stw r3, 0x80(r4)
    mflr r3
    stw r3, 0x84(r4)
    mfctr r3
    stw r3, 0x88(r4)
    mfxer r3
    stw r3, 0x8c(r4)
    mfsrr0 r3
    stw r3, 0x198(r4)
    mfsrr1 r3
    stw r3, 0x19c(r4)
    mr r5, r3
    mfmsr r3
    ori r3, r3, 0x30
    mtsrr1 r3
    lwz r3, 0xd4(r0)
    lis r5, (fn_80196250 + 0xF4)@ha
    addi r5, r5, (fn_80196250 + 0xF4)@l
    mtsrr0 r5
    rfi
original:
    mfsprg r4, 3
    mtcrf 255, r4
    mfsprg r4, 0
    mfsprg r5, 1
    mfsprg r6, 2
    nop
    nop
    stw r0, 0x0(r3)
    stw r1, 0x4(r3)
    stw r2, 0x8(r3)
    stmw r6, 0x18(r3)
    mfspr r0, GQR1
    stw r0, 0x1a8(r3)
    mfspr r0, GQR2
    stw r0, 0x1ac(r3)
    mfspr r0, GQR3
    stw r0, 0x1b0(r3)
    mfspr r0, GQR4
    stw r0, 0x1b4(r3)
    mfspr r0, GQR5
    stw r0, 0x1b8(r3)
    mfspr r0, GQR6
    stw r0, 0x1bc(r3)
    mfspr r0, GQR7
    stw r0, 0x1c0(r3)
    mfdar r4
    b fn_80196394
}

void fn_80196394(OSContext* context, u32 addr) {
    OSContext exceptionContext;

    OSClearContext(&exceptionContext);
    OSSetCurrentContext(&exceptionContext);
    lbl_802979F4(addr);
    OSSetCurrentContext(context);
    OSLoadContext(context);
}

asm void fn_801963F8(void) {
    nofralloc
    mtsprg 0, r4
    mtsprg 1, r5
    mtsprg 2, r6
    mfcr r4
    mtsprg 3, r4
    mfsrr0 r5
    li r6, 0x7e
    slwi r6, r6, 24
    cmplw r5, r6
    blt original
    mfsrr0 r5
    li r6, 0x80
    slwi r6, r6, 24
    cmplw r5, r6
    bge original
    mfsrr1 r5
    rlwinm r6, r5, 0, 1, 1
    cmplwi r6, 0
    beq original
    mfsprg r4, 3
    mtcrf 255, r4
    mfsprg r4, 0
    mfsprg r5, 1
    mfsprg r6, 2
    mtsprg 0, r4
    lwz r4, 0xc0(r0)
    stw r3, 0xc(r4)
    mfsprg r3, 0
    stw r3, 0x10(r4)
    stw r5, 0x14(r4)
    lhz r3, 0x1a2(r4)
    ori r3, r3, 2
    sth r3, 0x1a2(r4)
    mfcr r3
    stw r3, 0x80(r4)
    mflr r3
    stw r3, 0x84(r4)
    mfctr r3
    stw r3, 0x88(r4)
    mfxer r3
    stw r3, 0x8c(r4)
    mfsrr0 r3
    stw r3, 0x198(r4)
    mfsrr1 r3
    stw r3, 0x19c(r4)
    mr r5, r3
    mfmsr r3
    ori r3, r3, 0x30
    mtsrr1 r3
    lwz r3, 0xd4(r0)
    lis r5, (fn_801963F8 + 0xF4)@ha
    addi r5, r5, (fn_801963F8 + 0xF4)@l
    mtsrr0 r5
    rfi
original:
    mfsprg r4, 3
    mtcrf 255, r4
    mfsprg r4, 0
    mfsprg r5, 1
    mfsprg r6, 2
    nop
    nop
    stw r0, 0x0(r3)
    stw r1, 0x4(r3)
    stw r2, 0x8(r3)
    stmw r6, 0x18(r3)
    mfspr r0, GQR1
    stw r0, 0x1a8(r3)
    mfspr r0, GQR2
    stw r0, 0x1ac(r3)
    mfspr r0, GQR3
    stw r0, 0x1b0(r3)
    mfspr r0, GQR4
    stw r0, 0x1b4(r3)
    mfspr r0, GQR5
    stw r0, 0x1b8(r3)
    mfspr r0, GQR6
    stw r0, 0x1bc(r3)
    mfspr r0, GQR7
    stw r0, 0x1c0(r3)
    b fn_80196538
}

void fn_80196538(OSContext* context) {
    OSContext exceptionContext;

    OSClearContext(&exceptionContext);
    OSSetCurrentContext(&exceptionContext);
    lbl_802979F4(context->srr0);
    OSSetCurrentContext(context);
    OSLoadContext(context);
}

void fn_80196590(void) {
    if (lbl_802979F8 == 1) {
        *VECTOR_DSI = *DSI_ORIG;
        FlushCode(VECTOR_DSI);
        *VECTOR_ISI = *ISI_ORIG;
        FlushCode(VECTOR_ISI);
    }
}

void fn_80196620(void) {
    if (lbl_802979F8 == 1) {
        register u32 sr = lbl_802979FC;
        register u32 msr;

        asm {
            mtsr 7, sr
        }
        asm {
            mfmsr msr
        }
        fn_8019608C(msr & ~0x30, lbl_80297A00);
    }
}
}
