// SDK unit .text 0x8016B0C8..0x8016B17C: the PPC special-register accessors of
// Dolphin base/PPCArch (one or two instructions each). C cannot read or write
// these registers, so the bodies are MW `asm` functions, as in OSCache.c.
// Retail names: PPCMfmsr, PPCMtmsr, PPCMfhid0, fn_8016B0E0 (mtspr HID0), PPCMfl2cr,
// PPCMtl2cr, PPCMtdec, PPCSync, PPCHalt, PPCMffpscr, PPCMtfpscr, PPCMfhid2,
// PPCMthid2, PPCMtwpar.

#include <dolphin/base/PPCArch.h>

asm u32 PPCMfmsr(void) {
    nofralloc
    mfmsr r3
    blr
}

asm void PPCMtmsr(register u32 val) {
    nofralloc
    mtmsr r3
    blr
}

asm u32 PPCMfhid0(void) {
    nofralloc
    mfspr r3, HID0
    blr
}

extern "C" {
asm void fn_8016B0E0(register u32 val) {
    nofralloc
    mtspr HID0, r3
    blr
}
}

asm u32 PPCMfl2cr(void) {
    nofralloc
    mfspr r3, L2CR
    blr
}

asm void PPCMtl2cr(register u32 val) {
    nofralloc
    mtspr L2CR, r3
    blr
}

asm void PPCMtdec(register u32 val) {
    nofralloc
    mtdec r3
    blr
}

asm void PPCSync(void) {
    nofralloc
    sc
    blr
}

asm void PPCHalt(void) {
    nofralloc
    sync
loop:
    nop
    li r3, 0
    nop
    b loop
}

asm u32 PPCMffpscr(void) {
    nofralloc
    stwu r1, -0x18(r1)
    stfd f31, 0x10(r1)
    mffs f31
    stfd f31, 0x8(r1)
    lwz r3, 0xc(r1)
    lfd f31, 0x10(r1)
    addi r1, r1, 0x18
    blr
}

asm void PPCMtfpscr(register u32 val) {
    nofralloc
    stwu r1, -0x20(r1)
    stfd f31, 0x18(r1)
    li r4, 0
    stw r4, 0x10(r1)
    stw r3, 0x14(r1)
    lfd f31, 0x10(r1)
    mtfsf 255, f31
    lfd f31, 0x18(r1)
    addi r1, r1, 0x20
    blr
}

asm u32 PPCMfhid2(void) {
    nofralloc
    mfspr r3, 920
    blr
}

asm void PPCMthid2(register u32 val) {
    nofralloc
    mtspr 920, r3
    blr
}

asm void PPCMtwpar(register u32 val) {
    nofralloc
    mtspr WPAR, r3
    blr
}
