// REL unit .text 0x1F3A5C..0x1F3BE8: meta field registration of vvFireComet.
// fn_80056B18 is called with r4 holding only the high half of
// lbl_1_data_2B810 (retail reads an unset register; the callee takes the meta
// object alone).
#define VV_FIND_ONE_ARG // caller leaves r4 stale
#include "rel/vv_fire.h"

extern "C" {
void fn_8003A1D4(FField* f, float v);
void fn_8001F2FC(FField* f, int a);
extern char lbl_1_data_2B810[];
extern float lbl_1_rodata_17470;
extern u32 lbl_1_bss_59A44;
}

#pragma opt_propagation off
extern "C" void fn_1_X001F3A5C() {
    char* str = lbl_1_data_2B810;
    FireBss* b = &lbl_1_bss_59828;
    FRt* m = b->comet;
    s32 idx = fn_80056B18(m);
    fn_800566BC(m, str + 0x29C, 9);
    fn_8003A1D4((FField*)fn_80056674(m, idx), lbl_1_rodata_17470);
    FField* f = (FField*)fn_80056674(m, idx + 1);
    if (lbl_1_bss_59A44 == 0) lbl_1_bss_59A44 = fn_800575B0(lbl_802329D0->f34);
    f->f38 = lbl_1_bss_59A44;
    f = (FField*)fn_80056674(m, idx + 2);
    if (b->slot1C8 == 0) b->slot1C8 = fn_800575B0(lbl_802329D0->f34);
    f->f38 = b->slot1C8;
    f->f3C = 0;
    f = (FField*)fn_80056674(m, idx + 3);
    if (b->slot190 == 0) b->slot190 = fn_800575B0(lbl_802329D0->f34);
    f->f38 = b->slot190;
    f->f3C = 0;
    fn_8001F2FC((FField*)fn_80056674(m, idx + 7), 1);
    ((FField*)fn_80056674(m, idx + 8))->f14 = 4;
    fn_80056738(m, str + 0x334, str + 0x358, str + 0x37C, idx);
}
