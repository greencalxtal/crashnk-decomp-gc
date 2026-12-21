// REL unit .text 0x228EC4..0x2291F8: vvSmartParticleArray meta fields and
// vvTexturedParticleArray instantiate.
#include "rel/vv_particle.h"

extern "C" {
void fn_8001F2FC(void* f, int a);
void fn_80045A94(void* f, int a);
extern s32* lbl_1_bss_5FC78;
extern u32 lbl_8023ADA8;
extern char lbl_1_data_32A30[];
extern char lbl_1_data_32EE0[];
}

struct FieldInfo {
    u8 pad0[0x26];
    u8 b26;     // 0x26
    u8 pad27[0x38 - 0x27];
    u32 f38;
    u8 pad3C[4];
    s32 f40;
};

static inline u32 textureType() {
    if (lbl_8023ADA8 == 0) lbl_8023ADA8 = fn_800575B0(lbl_802329D0->f34);
    return lbl_8023ADA8;
}

extern "C" void fn_1_228EC4(void* unused) {
    void* m = lbl_1_bss_5FC78;
    char* str = lbl_1_data_32A30;
    s32 idx = fn_80056B18(m, str);
    fn_800566BC(m, str + 0x20, 6);
    fn_8001F2FC(fn_80056674(m, idx), 1);
    fn_80045A94(fn_80056674(m, idx + 1), 1);
    fn_80045A94(fn_80056674(m, idx + 2), 1);
    FieldInfo* f = (FieldInfo*)fn_80056674(m, idx + 4);
    textureType();
    f->f38 = lbl_8023ADA8;
    f->f40 = 2;
    f->b26 = 0;
    ((FieldInfo*)fn_80056674(m, idx + 5))->b26 = 0;
    fn_80056738(m, str + 0xA4, str + 0xBC, str + 0xD4, idx);
}

struct TexturedParticleArray : ParticleBase {
    u8 pad48[8];
    RefT r50, r54;
    TexturedParticleArray() {
        vt = (void**)lbl_1_data_32EE0;
        r50.p = 0;
        r54.p = 0;
    }
    ~TexturedParticleArray() { vt = (void**)lbl_1_data_32EE0; }
};

extern "C" s32 fn_1_228FE4() {
    TexturedParticleArray* p = new TexturedParticleArray;
    s32 r = *(s32*)((char*)p + lbl_802329D0->off);
    delete p;
    return r;
}
