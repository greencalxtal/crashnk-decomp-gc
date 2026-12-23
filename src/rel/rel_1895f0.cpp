// REL unit .text 0x1895F0..0x1896BC: builds the field entry of the class at lbl_1_bss_4A05C
// (fields 0x3B8..0x404 of the registration block), retail fn_1_1895F0.
#include "rel/meta_reg.h"

extern "C" {
extern void* lbl_1_bss_4A05C;
extern void* lbl_1_bss_4A06C;
s32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, const char* name, s32 count);
void* fn_80056674(void* meta, s32 index);
void* fn_800575B0(void* ctx34);
void fn_80056738(void* object, void* a, void* b, void* c, void* value);

void fn_1_1895F0() {
    void* meta = lbl_1_bss_4A05C;
    s32 n = fn_80056B18(meta);
    fn_800566BC(meta, (const char*)(lbl_1_data_20160 + 0x3B8), 3);
    u8* field = (u8*)fn_80056674(meta, n + 2);
    if (lbl_1_bss_4A06C == 0)
        lbl_1_bss_4A06C = fn_800575B0(*(void**)((char*)lbl_802329D0 + 0x34));
    *(void**)(field + 0x38) = lbl_1_bss_4A06C;
    field[0x34] = 1;
    fn_80056738(meta, lbl_1_data_20160 + 0x3EC, lbl_1_data_20160 + 0x3F8, lbl_1_data_20160 + 0x404, (void*)n);
}
}
