// main_rel unit .text 0x2228AC-0x222A28
#include "rel/vv_flare.h"

extern "C" {
extern void* lbl_1_bss_5F0B8[];
extern u32 lbl_80239380;
extern u32 lbl_802396C8;
extern u32 lbl_802408A8;
void fn_1_222A48();
}

#pragma opt_propagation off
extern "C" void fn_1_2228AC() {
    void* m = lbl_1_bss_5F0B8[0];
    char* str = lbl_1_data_31EB0;
    s32 idx = META_COUNT(m);
    fn_800566BC(m, str + 0x358, 3);
    u8* p = fn_80056674(m, idx);
    U32_AT(p, 0x38) = lazyHandle(&lbl_80239380);
    p[0x34] = 1;
    p[0x26] = 0;
    p = fn_80056674(m, idx + 1);
    U32_AT(p, 0x38) = lazyHandle(&lbl_802396C8);
    p = fn_80056674(m, idx + 2);
    U32_AT(p, 0x38) = lazyHandle(&lbl_802408A8);
    p[0x34] = 1;
    fn_80056738(m, str + 0x390, str + 0x39C, str + 0x3A8, idx);
    fn_80056B24((void*)fn_1_222A48);
}
