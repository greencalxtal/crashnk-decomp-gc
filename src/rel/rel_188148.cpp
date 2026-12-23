// REL unit .text 0x188148..0x188228: field setup of the class at lbl_1_bss_4A00C
// (creator table at +0x1FC, flag on field 5, cached meta in lbl_80232AF8).
#include "rel/meta_reg.h"

extern "C" {
extern void* lbl_1_bss_4A00C;
extern void* lbl_80232AF8;
s32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, void* creators, s32 count);
void* fn_80056674(void* meta, s32 index);
void fn_8001F2FC(void* field, s32 value);
void fn_80056738(void* meta, void* names, void* slots, void* offsets, s32 first);
u32 fn_800575B0(u32 arg);

void fn_1_188148(void) {
    u8* d = lbl_1_data_20160;
    void* meta = lbl_1_bss_4A00C;
    s32 n = fn_80056B18(meta);
    fn_800566BC(meta, d + 0x1fc, 8);
    fn_8001F2FC(fn_80056674(meta, n + 5), 1);
    u8* f = (u8*)fn_80056674(meta, n + 7);
    if (lbl_80232AF8 == 0) lbl_80232AF8 = (void*)fn_800575B0(*(u32*)((u8*)lbl_802329D0 + 0x34));
    *(void**)(f + 0x38) = lbl_80232AF8;
    f[0x34] = 1;
    fn_80056738(meta, d + 0x280, d + 0x2a0, d + 0x2c0, n);
}
}
