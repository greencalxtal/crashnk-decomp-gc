// REL unit .text 0x187AB0..0x187B7C: field setup of the class at lbl_1_bss_49FF8.
// The cached meta pointer in lbl_80233838 is filled on first use.
#include "rel/meta_reg.h"

extern "C" {
extern void* lbl_1_bss_49FF8;
extern void* lbl_80233838;
s32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, void* creators, s32 count);
void* fn_80056674(void* meta, s32 index);
void fn_80056738(void* meta, void* names, void* slots, void* offsets, s32 first);
u32 fn_800575B0(u32 arg);

void fn_1_187AB0(void) {
    u8* d = lbl_1_data_20160;
    void* meta = lbl_1_bss_49FF8;
    s32 n = fn_80056B18(meta);
    fn_800566BC(meta, d + 0x128, 1);
    u8* f = (u8*)fn_80056674(meta, n);
    if (lbl_80233838 == 0) lbl_80233838 = (void*)fn_800575B0(*(u32*)((u8*)lbl_802329D0 + 0x34));
    *(void**)(f + 0x38) = lbl_80233838;
    f[0x34] = 1;
    fn_80056738(meta, d + 0x134, d + 0x138, d + 0x13c, n);
}
}
