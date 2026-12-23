// REL unit .text 0x20B2BC..0x20B41C: meta field registration of the env map shader.
#define VV_FIND_ONE_ARG
#include "rel/vv_particle.h"

extern "C" {
void fn_80056B24(void* callback);
void fn_1_20A9C8();
void fn_1_20ABB4();
void fn_1_20B43C();
extern u8* lbl_1_bss_5CA08[];  // meta object
extern u8* lbl_1_bss_5C9F4;  // meta object
extern u32 lbl_80239738;
extern u32 lbl_802396C8;
extern char lbl_1_data_2E600[];

#pragma opt_propagation off
void fn_1_X0020B2BC() {
    char* str = lbl_1_data_2E600;
    void* m = lbl_1_bss_5CA08[0];
    s32 idx = fn_80056B18(m);
    fn_800566BC(m, str + 0xC0, 2);
    u8* f = fn_80056674(m, idx);
    if (lbl_80239738 == 0) lbl_80239738 = fn_800575B0(lbl_802329D0->f34);
    *(u32*)(f + 0x38) = lbl_80239738;
    *(u32*)(f + 0x40) = 2;
    f[0x26] = 0;
    f = fn_80056674(m, idx + 1);
    if (lbl_802396C8 == 0) lbl_802396C8 = fn_800575B0(lbl_802329D0->f34);
    *(u32*)(f + 0x38) = lbl_802396C8;
    *(u32*)(f + 0x40) = 2;
    f[0x26] = 0;
    fn_80056738(m, str + 0xF8, str + 0x100, str + 0x108, idx);
    *(void**)(lbl_1_bss_5CA08[0] + 0x40) = (void*)fn_1_20A9C8;
    *(void**)(lbl_1_bss_5C9F4 + 0x3C) = (void*)fn_1_20ABB4;
    fn_80056B24((void*)fn_1_20B43C);
}
}
