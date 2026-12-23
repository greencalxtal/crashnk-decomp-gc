// REL unit .text 0x1884B4..0x188580: field setup of the class at lbl_1_bss_4A034
// (creator table at +0x2FC). The cached meta pointer is in lbl_1_bss_4A03C.
#include "rel/meta_reg.h"

extern "C" {
extern void* lbl_1_bss_4A034;
extern void* lbl_1_bss_4A03C;
s32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, void* creators, s32 count);
void* fn_80056674(void* meta, s32 index);
void fn_80056738(void* meta, void* names, void* slots, void* offsets, s32 first);
u32 fn_800575B0(u32 arg);

void fn_1_1884B4(void) {
    u8* d = lbl_1_data_20160;
    void* meta = lbl_1_bss_4A034;
    s32 n = fn_80056B18(meta);
    fn_800566BC(meta, d + 0x2fc, 1);
    u8* f = (u8*)fn_80056674(meta, n);
    if (lbl_1_bss_4A03C == 0) lbl_1_bss_4A03C = (void*)fn_800575B0(*(u32*)((u8*)lbl_802329D0 + 0x34));
    *(void**)(f + 0x38) = lbl_1_bss_4A03C;
    f[0x34] = 1;
    fn_80056738(meta, d + 0x300, d + 0x304, d + 0x308, n);
}
}
