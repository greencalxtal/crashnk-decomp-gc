// REL unit .text 0xB6FF4..0xB7524: integrates, reads and copies a kart state.
#include "global.h"

extern char* lbl_1_bss_28B0;
extern f32 lbl_1_rodata_15150;
extern f32 lbl_1_rodata_15154;
extern f32 lbl_1_rodata_15158;
extern f32 lbl_1_rodata_1515C;
extern f32 lbl_1_rodata_15168;
extern f32 lbl_1_rodata_1516C;
extern f32 lbl_1_rodata_15170;
extern f32 lbl_1_rodata_15174;
extern f32 lbl_1_rodata_15178;
extern f32 lbl_1_rodata_1517C;
extern f32 lbl_1_rodata_15180;
extern f32 lbl_1_rodata_15184;
extern "C" void fn_800AB150(void* q, f32* a, f32* b, f32* c);
extern "C" void fn_800AAE38(void* q, f32 x, f32 y, f32 z);
extern "C" void fn_1_B626C(char* self, void* s);
extern "C" void fn_1_AE61C(f32* out, void* arg);
extern "C" void fn_1_28A70(void* s, f32* out, s32 bits, f32 lo, f32 hi);
extern "C" void fn_1_62AC0(void* s, f32* out, u32 len, f32 a, f32 b);
extern "C" void fn_1_B7524(f32* out, const f32* in);

extern "C" void fn_1_B6FF4(char* self, u32 ms) {
    f32 v[3];
    f32 w[3];
    f32 a, b, c;
    f32 dt = (f32)ms / lbl_1_rodata_15154;
    v[0] = *(f32*)(self + 0x30) * dt;
    v[1] = *(f32*)(self + 0x34) * dt;
    v[2] = *(f32*)(self + 0x38) * dt;
    *(f32*)(self + 0x0C) += v[0];
    *(f32*)(self + 0x10) += v[1];
    *(f32*)(self + 0x14) += v[2];
    w[0] = *(f32*)(self + 0x40) * dt;
    w[1] = *(f32*)(self + 0x44) * dt;
    w[2] = *(f32*)(self + 0x48) * dt;
    fn_800AB150(self + 0x54, &a, &b, &c);
    f32 k = lbl_1_rodata_15158;
    f32 z = k * w[2] + k * c;
    f32 x = k * -w[0] + k * a;
    f32 y = k * -w[1] + k * b;
    fn_800AAE38(self + 0x54, lbl_1_rodata_1515C * x, lbl_1_rodata_1515C * y,
                lbl_1_rodata_1515C * z);
}

extern "C" void fn_1_B71A8(char* self, void* s) {
    f32 ref[3];
    f32 v[3];
    fn_1_B626C(self, s);
    fn_1_AE61C(ref, *(void**)(lbl_1_bss_28B0 + 0x17C));
    fn_1_28A70(s, (f32*)(self + 0x0C), 0x10, lbl_1_rodata_15168, lbl_1_rodata_1516C);
    *(f32*)(self + 0x0C) += ref[0];
    *(f32*)(self + 0x10) += ref[1];
    *(f32*)(self + 0x14) += ref[2];
    fn_1_62AC0(s, (f32*)(self + 0x54), 8, lbl_1_rodata_15170, lbl_1_rodata_15174);
    fn_1_28A70(s, v, 0x10, lbl_1_rodata_15178, lbl_1_rodata_1517C);
    *(f32*)(self + 0x30) = v[0];
    *(f32*)(self + 0x34) = v[1];
    *(f32*)(self + 0x38) = v[2];
    *(f32*)(self + 0x3C) = lbl_1_rodata_15174;
    fn_1_28A70(s, v, 0xA, lbl_1_rodata_15180, lbl_1_rodata_15184);
    *(f32*)(self + 0x40) = v[0];
    *(f32*)(self + 0x44) = v[1];
    *(f32*)(self + 0x48) = v[2];
    *(f32*)(self + 0x4C) = lbl_1_rodata_15174;
}

extern "C" void fn_1_B734C(char* self, char* s) {
    f32 out[4];
    f32 in[8];
    f32 stale; // retail stores the never-set callee-saved f31 into self+0x4C
    *(u8*)(self + 0x20) = *(u8*)(s + 0x44);
    *(u32*)(self + 0x0C) = *(u32*)(s + 0x10);
    *(u32*)(self + 0x10) = *(u32*)(s + 0x14);
    *(u32*)(self + 0x14) = *(u32*)(s + 0x18);
    char* obj = *(char**)(s + 0x70);
    if (obj != 0) {
        f32* p = (f32*)**(char***)(obj + 0x2C);
        *(f32*)(self + 0x30) = p[0x10];
        *(f32*)(self + 0x34) = p[0x11];
        *(f32*)(self + 0x38) = p[0x12];
        *(f32*)(self + 0x3C) = p[0x13];
        f32* m = *(f32**)(**(char***)(obj + 0x2C) + 0x94);
        in[0] = m[0x10];
        in[4] = m[0x14];
        in[5] = m[0x15];
        in[6] = m[0x16];
        in[7] = m[0x17];
        fn_1_B7524(out, in);
        *(f32*)(self + 0x54) = out[0];
        *(f32*)(self + 0x58) = out[1];
        *(f32*)(self + 0x5C) = out[2];
        *(f32*)(self + 0x60) = out[3];
        p = (f32*)**(char***)(*(char**)(s + 0x70) + 0x2C);
        *(f32*)(self + 0x40) = p[0x1C];
        *(f32*)(self + 0x44) = p[0x1D];
        *(f32*)(self + 0x48) = p[0x1E];
        *(f32*)(self + 0x4C) = p[0x1F];
    } else {
        *(f32*)(self + 0x30) = *(f32*)(s + 0x80);
        *(f32*)(self + 0x34) = *(f32*)(s + 0x84);
        *(f32*)(self + 0x38) = *(f32*)(s + 0x88);
        *(f32*)(self + 0x3C) = *(f32*)(s + 0x8C);
        f32 k = *(f32*)(s + 0x90);
        *(f32*)(self + 0x30) *= k;
        *(f32*)(self + 0x34) *= k;
        *(f32*)(self + 0x38) *= k;
        fn_1_B7524(out, (f32*)(s + 0x50));
        *(f32*)(self + 0x54) = out[0];
        *(f32*)(self + 0x58) = out[1];
        *(f32*)(self + 0x5C) = out[2];
        *(f32*)(self + 0x60) = out[3];
        *(f32*)(self + 0x40) = lbl_1_rodata_15150;
        *(f32*)(self + 0x44) = lbl_1_rodata_15150;
        *(f32*)(self + 0x48) = lbl_1_rodata_15150;
        *(f32*)(self + 0x4C) = stale;
    }
}
