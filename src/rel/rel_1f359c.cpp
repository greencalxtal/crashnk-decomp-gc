// REL unit .text 0x1F359C..0x1F3768: meta field registration of
// vvFireWorkSystem. Names are local placeholders.
#define VV_FIND_ONE_ARG // caller leaves r4 stale
#include "rel/vv_fire.h"

extern "C" {
void fn_8003A1D4(FField* f, float v);
void fn_8005DE90();
void fn_800AF074();
extern char lbl_1_data_2B810[];
extern float lbl_1_rodata_17470;
extern float lbl_1_rodata_17478;
extern u32 lbl_1_bss_599B8;
extern u32 lbl_1_bss_599F0;
extern u32 lbl_80233854;
extern u32 lbl_80239BEC;
}

struct WField {
    u8 pad0[0x14];
    u16 f14;
    u8 pad16[0x38 - 0x16];
    u32 f38;
    u32 f3C;
};
static inline void setF14(FField* f, u16 v) { f->f14 = v; }
#define WF(x) ((WField*)fn_80056674(m, x))

static inline FRt* loadMeta(u32* slot) { return (FRt*)*slot; }

#pragma opt_propagation off
extern "C" void fn_1_X001F359C() {
    char* str = lbl_1_data_2B810;
    FRt* m = loadMeta(&lbl_1_bss_599F0);
    s32 idx = fn_80056B18(m);
    fn_800566BC(m, str + 0x164, 10);
    fn_8003A1D4((FField*)fn_80056674(m, idx), lbl_1_rodata_17478);
    fn_8003A1D4((FField*)fn_80056674(m, idx + 2), lbl_1_rodata_17470);
    WField* f = WF(idx + 3);
    if (lbl_80233854 == 0) fn_8005DE90();
    f->f3C = lbl_80233854;
    f = WF(idx + 5);
    if (lbl_80239BEC == 0) fn_800AF074();
    f->f3C = lbl_80239BEC;
    setF14((FField*)fn_80056674(m, idx + 6), 0x3C);
    f = WF(idx + 7);
    if (lbl_1_bss_599B8 == 0) lbl_1_bss_599B8 = fn_800575B0(lbl_802329D0->f34);
    f->f38 = lbl_1_bss_599B8;
    setF14((FField*)fn_80056674(m, idx + 8), 0x1C);
    f = WF(idx + 9);
    if (lbl_1_bss_599B8 == 0) lbl_1_bss_599B8 = fn_800575B0(lbl_802329D0->f34);
    f->f38 = lbl_1_bss_599B8;
    fn_80056738(m, str + 0x208, str + 0x230, str + 0x258, idx);
}
