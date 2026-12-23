// main_rel unit .text 0x218FCC-0x2190EC
// Meta field setup.
#include "rel/vv_sortable.h"

extern "C" {
extern void* lbl_1_bss_5D90C;
void fn_80045A94(void* field, int v);
extern const float lbl_1_rodata_17838;
extern const float lbl_1_rodata_1783C;
extern u32 lbl_802395D0;
}

extern "C" void fn_1_218FCC() {
    char* str = lbl_1_data_30AB8;
    void* m = lbl_1_bss_5D90C;
    s32 idx = fn_80056B18(m, str);
    fn_800566BC(m, str + 0x15C, 4);
    fn_8003A1D4(fn_80056674(m, idx), lbl_1_rodata_17838);
    fn_8003A1D4(fn_80056674(m, idx + 1), lbl_1_rodata_1783C);
    u8* f = fn_80056674(m, idx + 2);
    fn_80045A94(f, -1);
    f[0x26] = 0;
    f = fn_80056674(m, idx + 3);
    if (lbl_802395D0 == 0) lbl_802395D0 = fn_800575B0(lbl_802329D0->f34);
    *(u32*)(f + 0x38) = lbl_802395D0;
    f[0x34] = 1;
    f[0x26] = 0;
    fn_80056738(m, str + 0x19C, str + 0x1AC, str + 0x1BC, idx);
}
