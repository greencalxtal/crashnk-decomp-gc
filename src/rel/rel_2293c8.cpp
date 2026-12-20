// REL unit .text 0x2293C8..0x2295AC: vvTexturedParticleArray meta fields and
// the instantiate of the class that follows (fn_1_2294E8).
#include "rel/vv_particle.h"

extern "C" {
void fn_1_2295AC(void* self, int del, Glob* g);
extern s32* lbl_1_bss_5FC98;
extern u32 lbl_80232AB0;
extern char lbl_1_data_32A30[];
extern void* lbl_1_data_1E2F8[];
extern void* lbl_80219D14[];
extern void* lbl_80218990[];
extern void* lbl_802155B8[];
extern void* lbl_80218628[];
extern void* lbl_1_data_32F70[];
}

struct FieldInfo {
    u8 pad0[0x34];
    u8 b34;     // 0x34
    u8 pad35[3];
    u32 f38;
};

static inline u32 textureType() {
    if (lbl_80232AB0 == 0) lbl_80232AB0 = fn_800575B0(lbl_802329D0->f34);
    return lbl_80232AB0;
}

extern "C" void fn_1_2293C8(void* unused) {
    void* m = lbl_1_bss_5FC98;
    char* str = lbl_1_data_32A30;
    s32 idx = fn_80056B18(m, str);
    fn_800566BC(m, str + 0x10C, 2);
    FieldInfo* a = (FieldInfo*)fn_80056674(m, idx);
    textureType();
    a->f38 = lbl_80232AB0;
    a->b34 = 1;
    FieldInfo* b = (FieldInfo*)fn_80056674(m, idx + 1);
    textureType();
    b->f38 = lbl_80232AB0;
    b->b34 = 1;
    fn_80056738(m, str + 0x12C, str + 0x134, str + 0x13C, idx);
}

struct Raw58 : ObjBase {
    u32 w[0x14];
};

extern "C" s32 fn_1_2294E8() {
    Raw58* p = new Raw58;
    if (p) {
        p->vt = lbl_1_data_1E2F8;
        p->w[0] = 0;        // 0x08
        p->vt = lbl_80219D14;
        p->w[1] = 0;        // 0x0C
        p->w[2] = 0;        // 0x10
        p->vt = lbl_80218990;
        p->w[5] = 0;        // 0x1C
        p->vt = lbl_802155B8;
        p->w[6] = 0;        // 0x20
        p->vt = lbl_80218628;
        p->w[8] = 0;        // 0x28
        p->vt = lbl_1_data_32F70;
    }
    s32 r = *(s32*)((char*)p + lbl_802329D0->off);
    fn_1_2295AC(p, 1, lbl_802329D0);
    return r;
}
