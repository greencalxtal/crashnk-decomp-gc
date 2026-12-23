// main_rel unit .text 0x221CB0-0x221ED0
#include "rel/vv_flare.h"

extern "C" {
extern void* lbl_1_bss_5F05C[];
extern u32 lbl_80239990;
extern u32 lbl_80239928;
extern const f32 lbl_1_rodata_178B8;
extern const f32 lbl_1_rodata_178BC;
extern const f32 lbl_1_rodata_178CC;
extern const f32 lbl_1_rodata_178D0;
extern const f32 lbl_1_rodata_178D4;
}

#pragma opt_propagation off
extern "C" void fn_1_221CB0() {
    void* m = lbl_1_bss_5F05C[0];
    char* str = lbl_1_data_31EB0;
    s32 idx = META_COUNT(m);
    fn_800566BC(m, str + 0x1AC, 0xF);
    fn_8003A1D4(fn_80056674(m, idx), lbl_1_rodata_178CC);
    fn_8003A1D4(fn_80056674(m, idx + 1), lbl_1_rodata_178B8);
    fn_8001F2FC(fn_80056674(m, idx + 2), 1);
    fn_8003A1D4(fn_80056674(m, idx + 3), lbl_1_rodata_178B8);
    fn_8003A1D4(fn_80056674(m, idx + 4), lbl_1_rodata_178B8);
    fn_8003A1D4(fn_80056674(m, idx + 5), lbl_1_rodata_178BC);
    fn_80071A18(fn_80056674(m, idx + 7), 0xFFFFFF);
    fn_8003A1D4(fn_80056674(m, idx + 8), lbl_1_rodata_178D0);
    fn_8003A1D4(fn_80056674(m, idx + 9), lbl_1_rodata_178D4);
    u8* p = fn_80056674(m, idx + 0xB);
    U32_AT(p, 0x38) = lazyHandle(&lbl_80239990);
    p[0x34] = 1;
    fn_80056674(m, idx + 0xC)[0x26] = 0;
    fn_80045A94(fn_80056674(m, idx + 0xD), -1);
    p = fn_80056674(m, idx + 0xE);
    U32_AT(p, 0x38) = lazyHandle(&lbl_80239928);
    p[0x34] = 1;
    p[0x26] = 0;
    fn_80056738(m, str + 0x238, str + 0x274, str + 0x2B0, idx);
}
