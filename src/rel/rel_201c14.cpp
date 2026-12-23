// REL unit .text 0x201C14..0x201E3C: meta field registration of
// vvExpSparksGen2.
#define VV_FIND_ONE_ARG // caller leaves r4 stale
#include "rel/vv_fire.h"

struct ExpField {
    u8 pad0[0x14];
    u16 f14;
    u8 pad16[0x26 - 0x16];
    u8 f26;
    u8 pad27;
    u8 f28;
    u8 pad29[0x3C - 0x29];
    u32 f3C;
};

struct ExpVec2 {
    float x, y;
};

extern "C" {
void fn_80045A94(void* f, int a);
void fn_8003A1D4(void* f, float v);
void fn_800AD3B4(void* f, ExpVec2* v);
void fn_8006D7D4();    // fills lbl_80233B44
extern u32 lbl_80233B44;
extern char lbl_1_data_2D460[];
extern FRt* lbl_1_bss_5B998;
}

static inline FRt* expMeta() {
    FRt** slot = &lbl_1_bss_5B998;
    return *slot;
}

static inline ExpField* expField(FRt* m, s32 idx) {
    return (ExpField*)fn_80056674(m, idx);
}

static inline void expVec2(FRt* m, s32 idx, float x, float y) {
    ExpField* f = expField(m, idx);
    ExpVec2 v;
    v.x = x;
    v.y = y;
    fn_800AD3B4(f, &v);
}

#pragma opt_propagation off
#pragma pool_data off
extern "C" void fn_1_X00201C14() {
    char* str = lbl_1_data_2D460;
    FRt* m = expMeta();
    s32 idx = fn_80056B18(m);
    fn_800566BC(m, str + 0x10, 0x13);
    ExpField* f = expField(m, idx + 2);
    if (lbl_80233B44 == 0) fn_8006D7D4();
    f->f3C = lbl_80233B44;
    fn_80045A94(expField(m, idx + 3), -1);
    f = expField(m, idx + 4);
    f->f14 = 4;
    f->f26 = 0;
    f->f28 = 4;
    fn_80045A94(expField(m, idx + 7), -1);
    fn_8003A1D4(expField(m, idx + 8), 1.0f);
    fn_8003A1D4(expField(m, idx + 9), -1.0f);
    expVec2(m, idx + 10, 0.1f, 0.1f);
    expVec2(m, idx + 11, 0.1f, 1.0f);
    expVec2(m, idx + 12, 0.1f, 1.0f);
    expVec2(m, idx + 13, 0.1f, 1.0f);
    expField(m, idx + 15)->f26 = 0;
    expField(m, idx + 16)->f26 = 0;
    expField(m, idx + 17)->f26 = 0;
    expField(m, idx + 18)->f26 = 0;
    fn_80056738(m, str + 0x124, str + 0x170, str + 0x1BC, idx);
}
