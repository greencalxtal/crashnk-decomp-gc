// REL unit .text 0x1E712C..0x1E7228: field setup of vvMotionBlurGeometry.
#define VV_FIND_ONE_ARG // caller leaves r4 stale
#include "rel/vv_fire.h"

extern "C" {
void fn_8003A1D4(FField* f, float v);
extern FRt* lbl_1_bss_566A4;
extern u32 lbl_8023ADA8;
extern char lbl_1_data_29C18[];
extern const float lbl_1_rodata_17380; // 0.1f
extern const float lbl_1_rodata_17384; // 1.0f
}

extern "C" void fn_1_1E712C() {
    FRt* m = lbl_1_bss_566A4;
    char* str = lbl_1_data_29C18;
    s32 base = fn_80056B18(m);
    fn_800566BC(m, str + 0x50C, 7);
    fn_8003A1D4((FField*)fn_80056674(m, base + 4), lbl_1_rodata_17380);
    fn_8003A1D4((FField*)fn_80056674(m, base + 5), lbl_1_rodata_17384);
    FField* f = (FField*)fn_80056674(m, base + 6);
    if (lbl_8023ADA8 == 0) lbl_8023ADA8 = fn_800575B0(lbl_802329D0->f34);
    f->f38 = lbl_8023ADA8;
    *(u8*)((char*)f + 0x34) = 1;
    fn_80056738(m, str + 0x580, str + 0x59C, str + 0x5B8, base);
}
