// REL unit .text 0xB6BB8..0xB6E10: writes a kart state to a bit stream.
#include "global.h"

extern char* lbl_1_bss_27C0;
extern f32 lbl_1_rodata_15108;
extern f32 lbl_1_rodata_1510C;
extern f32 lbl_1_rodata_15130;
extern f32 lbl_1_rodata_15134;
extern f32 lbl_1_rodata_15138;
extern f32 lbl_1_rodata_1513C;
extern f32 lbl_1_rodata_15140;
extern f32 lbl_1_rodata_15144;
extern f32 lbl_1_rodata_15148;
extern "C" void fn_1_B5FBC(char* self, void* s);
extern "C" void fn_1_AE61C(f32* out, void* arg);
extern "C" void fn_1_28194(void* s, f32* data, u32 len, f32 a, f32 b);
extern "C" void fn_1_B6E10(f32* out, const f32* in);
extern "C" void fn_1_2EDA4(void* s, f32* q, int bits, f32 lo, f32 hi);

extern "C" void fn_1_B6BB8(char* self, void* s) {
    f32 pos[3];
    f32 ref[3];
    f32 q[4];
    f32 v[3];
    f32 w[3];
    fn_1_B5FBC(self, s);
    pos[0] = *(f32*)(self + 0x10);
    pos[1] = *(f32*)(self + 0x14);
    pos[2] = *(f32*)(self + 0x18);
    fn_1_AE61C(ref, *(void**)(lbl_1_bss_27C0 + 0x50));
    pos[0] -= ref[0];
    pos[1] -= ref[1];
    pos[2] -= ref[2];
    fn_1_28194(s, pos, 0x10, lbl_1_rodata_15130, lbl_1_rodata_15134);
    fn_1_B6E10(q, (f32*)(self + 0x50));
    fn_1_2EDA4(s, q, 8, lbl_1_rodata_15138, lbl_1_rodata_1510C);
    char* obj = *(char**)(self + 0x70);
    if (obj != 0) {
        f32* p = (f32*)(**(char***)(obj + 0x2C) + 0x40);
        v[0] = p[0];
        v[1] = p[1];
        v[2] = p[2];
        fn_1_28194(s, v, 0x10, lbl_1_rodata_1513C, lbl_1_rodata_15140);
        p = (f32*)(**(char***)(*(char**)(self + 0x70) + 0x2C) + 0x70);
        w[0] = p[0];
        w[1] = p[1];
        w[2] = p[2];
        fn_1_28194(s, w, 0xA, lbl_1_rodata_15144, lbl_1_rodata_15148);
    } else {
        f32 k = *(f32*)(self + 0x90);
        v[0] = *(f32*)(self + 0x80) * k;
        v[1] = *(f32*)(self + 0x84) * k;
        v[2] = *(f32*)(self + 0x88) * k;
        fn_1_28194(s, v, 0x10, lbl_1_rodata_1513C, lbl_1_rodata_15140);
        w[0] = lbl_1_rodata_15108;
        w[1] = lbl_1_rodata_15108;
        w[2] = lbl_1_rodata_15108;
        fn_1_28194(s, w, 0xA, lbl_1_rodata_15144, lbl_1_rodata_15148);
    }
}
