// REL unit .text 0x1877AC..0x187824: field setup of the class at lbl_1_bss_49FD8
// (creator table at +0x98, named fields at +0xD8/+0xE8/+0xF8).
#include "rel/meta_reg.h"

extern "C" {
extern void* lbl_1_bss_49FD8;
s32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, void* creators, s32 count);
void fn_80056738(void* meta, void* names, void* slots, void* offsets, s32 first);

void fn_1_1877AC(void) {
    u8* d = lbl_1_data_20160;
    void* meta = lbl_1_bss_49FD8;
    s32 n = fn_80056B18(meta);
    fn_800566BC(meta, d + 0x98, 4);
    fn_80056738(meta, d + 0xd8, d + 0xe8, d + 0xf8, n);
}
}
