// REL unit .text 0x2112BC..0x2113DC: igListener meta field registration.
#define VV_FIND_ONE_ARG // fn_80056B18: retail leaves r4 stale
#include "rel/vv_volume.h"

struct Vec3 {
    float x, y, z;
};

extern "C" {
void fn_80031D30(void* f, const char* name);
void fn_800ADC60(void* field, const Vec3* v);
void fn_1_2110A0();
void fn_1_2113DC();
extern void* lbl_1_bss_5D478[];  // meta object
extern const float lbl_1_rodata_176E4;
}

static inline void* meta(void** p) { return *p; }

struct MetaTail {
    u8 pad0[0x3C];
    void (*f3C)();
};

#pragma opt_propagation off
extern "C" void fn_1_2112BC() {
    char* str = lbl_1_data_2F010;
    void* m = meta(lbl_1_bss_5D478);
    s32 idx = fn_80056B18(m);
    fn_800566BC(m, str + 0x8F0, 6);
    u8* first = fn_80056674(m, idx);
    *(unsigned short*)(first + 0x14) = 4;
    u8* f = fn_80056674(m, idx + 2);
    Vec3 a;
    a.x = lbl_1_rodata_176E4;
    a.y = lbl_1_rodata_176E4;
    a.z = lbl_1_rodata_176E4;
    fn_800ADC60(f, &a);
    fn_8003A1D4(fn_80056674(m, idx + 3), lbl_1_rodata_176E0);
    fn_8003A1D4(fn_80056674(m, idx + 4), lbl_1_rodata_176E0);
    f = fn_80056674(m, idx + 5);
    fn_80031D30(f, str + 0x98C);
    *(void (**)())(f + 0x34) = fn_1_2110A0;
    fn_80056738(m, str + 0x944, str + 0x95C, str + 0x974, idx);
    MetaTail* tail = (MetaTail*)lbl_1_bss_5D478[0];
    tail->f3C = fn_1_2113DC;
}
