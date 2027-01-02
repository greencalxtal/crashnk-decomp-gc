// REL unit .text 0x210E94..0x211054: igSource meta field registration.
#define VV_FIND_ONE_ARG // fn_80056B18: retail leaves r4 stale
#include "rel/vv_volume.h"

struct Vec3 {
    float x, y, z;
};

extern "C" {
void fn_80031D30(void* f, const char* name);
void fn_800ADC60(void* field, const Vec3* v);
void fn_1_210C30();
void fn_1_211054();
extern void* lbl_1_bss_5D444[];  // meta object
extern u32 lbl_1_bss_5D3D8;
extern const float lbl_1_rodata_176E4;
extern const float lbl_1_rodata_176E8;
extern const float lbl_1_rodata_176EC;
}

static inline void* meta(void** p) { return *p; }

struct MetaTail {
    u8 pad0[0x3C];
    void (*f3C)();
};

#pragma opt_propagation off
extern "C" void fn_1_210E94() {
    char* str = lbl_1_data_2F010;
    void* m = meta(lbl_1_bss_5D444);
    s32 idx = fn_80056B18(m);
    fn_800566BC(m, str + 0x68C, 9);
    u8* first = fn_80056674(m, idx);
    *(unsigned short*)(first + 0x14) = 4;
    fn_8003A1D4(fn_80056674(m, idx + 1), lbl_1_rodata_176E0);
    fn_8003A1D4(fn_80056674(m, idx + 2), lbl_1_rodata_176E4);
    u8* f = fn_80056674(m, idx + 3);
    Vec3 a;
    a.x = lbl_1_rodata_176E4;
    a.y = lbl_1_rodata_176E4;
    a.z = lbl_1_rodata_176E4;
    fn_800ADC60(f, &a);
    f = fn_80056674(m, idx + 4);
    Vec3 b;
    b.x = lbl_1_rodata_176E4;
    b.y = lbl_1_rodata_176E4;
    b.z = lbl_1_rodata_176E4;
    fn_800ADC60(f, &b);
    fn_8003A1D4(fn_80056674(m, idx + 5), lbl_1_rodata_176E8);
    fn_8003A1D4(fn_80056674(m, idx + 6), lbl_1_rodata_176EC);
    f = fn_80056674(m, idx + 7);
    fn_80031D30(f, str + 0x774);
    *(void (**)())(f + 0x34) = fn_1_210C30;
    SceneField* s = (SceneField*)fn_80056674(m, idx + 8);
    s->f38 = sceneTexType(&lbl_1_bss_5D3D8);
    fn_80056738(m, str + 0x708, str + 0x72C, str + 0x750, idx);
    void (*tf)() = fn_1_211054;
    MetaTail* tail = (MetaTail*)lbl_1_bss_5D444[0];
    tail->f3C = tf;
}
