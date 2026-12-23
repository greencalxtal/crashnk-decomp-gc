// REL unit .text 0x22CE10..0x22CF84: meta fields of vvLightingInfo.
// fn_80056B18 takes the meta object alone (retail leaves a stale high half in r4).
#define VV_FIND_ONE_ARG
#include "rel/vv_light.h"

extern "C" {
extern void* lbl_1_bss_60978[];
extern u32 lbl_80239528;
extern u32 lbl_80233B00;
extern u32 lbl_1_bss_60944;
extern char lbl_1_data_33008[];
}

struct FieldInfo {
    u8 pad0[0x34];
    u8 b34;     // 0x34
    u8 pad35[3];
    u32 f38;
};

static inline u32 typeA() {
    if (lbl_80239528 == 0) lbl_80239528 = fn_800575B0(lbl_802329D0->f34);
    return lbl_80239528;
}
static inline u32 typeB() {
    if (lbl_80233B00 == 0) lbl_80233B00 = fn_800575B0(lbl_802329D0->f34);
    return lbl_80233B00;
}
static inline u32 typeC() {
    if (lbl_1_bss_60944 == 0) lbl_1_bss_60944 = fn_800575B0(lbl_802329D0->f34);
    return lbl_1_bss_60944;
}

static inline void* loadMeta(void** p) { return *p; }

#pragma opt_propagation off
extern "C" void fn_1_X0022CE10() {
    void* m = loadMeta(lbl_1_bss_60978);
    char* str = lbl_1_data_33008;
    s32 idx = fn_80056B18(m);
    fn_800566BC(m, str + 0x1CC, 3);
    FieldInfo* a = (FieldInfo*)fn_80056674(m, idx);
    typeA();
    a->f38 = lbl_80239528;
    a->b34 = 1;
    FieldInfo* b = (FieldInfo*)fn_80056674(m, idx + 1);
    typeB();
    b->f38 = lbl_80233B00;
    b->b34 = 1;
    FieldInfo* c = (FieldInfo*)fn_80056674(m, idx + 2);
    typeC();
    c->f38 = lbl_1_bss_60944;
    c->b34 = 1;
    fn_80056738(m, str + 0x200, str + 0x20C, str + 0x218, idx);
}
#pragma opt_propagation reset
