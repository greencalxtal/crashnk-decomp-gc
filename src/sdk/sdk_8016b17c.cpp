// SDK unit .text 0x8016B17C..0x8016B1AC: the rest of Dolphin base/PPCArch.
// fn_8016B0E0 is PPCMthid0.

#include <dolphin/base/PPCArch.h>

extern "C" void fn_8016B0E0(u32 val);

extern "C" void PPCDisableSpeculation(void) {
    fn_8016B0E0(PPCMfhid0() | 0x200);
}

extern "C" asm void PPCSetFpNonIEEEMode(void) {
    nofralloc
    mtfsb1 29
    blr
}
