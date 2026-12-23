// main_rel unit .text 0x219860-0x219948
// Meta field setup.
#include "rel/vv_sortable.h"

extern "C" {
extern void* lbl_1_bss_5D930;
extern const float lbl_1_rodata_17840;
extern u32 lbl_80240A60;
}

extern "C" void fn_1_219860() {
    char* str = lbl_1_data_30AB8;
    void* m = lbl_1_bss_5D930;
    s32 idx = fn_80056B18(m, str);
    fn_800566BC(m, str + 0x208, 4);
    u8* f = fn_80056674(m, idx);
    if (lbl_80240A60 == 0) lbl_80240A60 = fn_800575B0(lbl_802329D0->f34);
    *(u32*)(f + 0x38) = lbl_80240A60;
    f = fn_80056674(m, idx + 3);
    fn_8003A1D4(f, lbl_1_rodata_17840);
    f[0x26] = 0;
    fn_80056738(m, str + 0x248, str + 0x258, str + 0x268, idx);
}
