// REL unit .text 0x1F3E80..0x1F3F80: meta field registration of vvFireWork.
#define VV_FIND_ONE_ARG // caller leaves r4 stale
#include "rel/vv_fire.h"

extern "C" {
extern char lbl_1_data_2B810[];
}

#pragma opt_propagation off
extern "C" void fn_1_X001F3E80() {
    FField* f;
    char* str = lbl_1_data_2B810;
    FireBss* b = &lbl_1_bss_59828;
    FRt* m = b->work;
    s32 idx = fn_80056B18(m);
    fn_800566BC(m, str + 0x3B8, 2);
    f = (FField*)fn_80056674(m, idx);
    if (b->slot1C8 == 0) b->slot1C8 = fn_800575B0(lbl_802329D0->f34);
    f->f38 = b->slot1C8;
    f->f3C = 0;
    f = (FField*)fn_80056674(m, idx + 1);
    if (b->slot190 == 0) b->slot190 = fn_800575B0(lbl_802329D0->f34);
    f->f38 = b->slot190;
    f->f3C = 0;
    fn_80056738(m, str + 0x3C0, str + 0x3C8, str + 0x3D0, idx);
}
