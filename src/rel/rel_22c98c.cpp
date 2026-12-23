// REL unit .text 0x22C98C..0x22CC40: meta fields of vvLightingInfoManager and
// the instantiate helper of the class that follows.
// fn_80056B18 takes the meta object alone (retail leaves a stale high half in r4).
#define VV_FIND_ONE_ARG
#include "rel/vv_light.h"

extern "C" {
extern void* lbl_1_bss_60964[];
extern u32 lbl_80239528;
extern u32 lbl_80233B00;
extern char lbl_1_data_33008[];
extern void* lbl_801F7788[];
extern void* lbl_1_data_3322C[];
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

static inline void* loadMeta(void** p) { return *p; }

#pragma opt_propagation off
extern "C" void fn_1_X0022C98C() {
    void* m = loadMeta(lbl_1_bss_60964);
    char* str = lbl_1_data_33008;
    s32 idx = fn_80056B18(m);
    fn_800566BC(m, str + 0x124, 4);
    FieldInfo* a = (FieldInfo*)fn_80056674(m, idx);
    typeA();
    a->f38 = lbl_80239528;
    a->b34 = 1;
    FieldInfo* b = (FieldInfo*)fn_80056674(m, idx + 1);
    typeB();
    b->f38 = lbl_80233B00;
    b->b34 = 1;
    fn_80056738(m, str + 0x17C, str + 0x18C, str + 0x19C, idx);
}
#pragma opt_propagation reset

struct LightBase : ObjBase {
    ArrHandle h8;
    LightBase() {
        vt = lbl_1_data_1E2F8;
        h8.p = 0;
    }
    ~LightBase() { vt = lbl_1_data_1E2F8; }
};
struct LightMid : LightBase {
    u32 padC, pad10;
    LightMid() { vt = lbl_801F7788; }
    ~LightMid() { vt = lbl_801F7788; }
};
struct LightObj : LightMid {
    RefT r14, r18, r1C;
    LightObj() {
        vt = lbl_1_data_3322C;
        r14.p = 0;
        r18.p = 0;
        r1C.p = 0;
    }
    ~LightObj() { vt = lbl_1_data_3322C; }
};

extern "C" s32 fn_1_22CAAC() {
    LightObj* p = new LightObj;
    s32 r = *(s32*)((char*)p + lbl_802329D0->off);
    delete p;
    return r;
}
