// main_rel unit .text 0xFE9F8-0xFED24: HUD slide setup (FE9F8) and per-frame
// slide step (FEA50). The object keeps a start point (+0x8C), a target point
// (+0x98), a speed factor (+0xA8) and a progress value (+0xAC, 1.0 when done).
// Constants: rodata 15D48 is 1.0 (normalisation, clamp), 15D4C is the rest value.
#include "fake_tgmath.h"

typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

extern "C" f32 lbl_1_rodata_15D48;
extern "C" f32 lbl_1_rodata_15D4C;
extern "C" f32 lbl_1_rodata_15D50;
extern "C" void* lbl_1_bss_84C0; // timing context

extern "C" void fn_800AD840(void* a, void* b, void* c, f32 d);
extern "C" void fn_1_ED0E8(void* self, void* v);

extern "C" void fn_1_FE9F8(void* self, f32* v, f32 divisor, f32 a4) {
    char* s = (char*)self;
    *(f32*)(s + 0xA4) = a4;
    *(f32*)(s + 0x8C) = *(f32*)(s + 0x30);
    *(f32*)(s + 0x90) = *(f32*)(s + 0x34);
    *(f32*)(s + 0x94) = *(f32*)(s + 0x38);
    *(f32*)(s + 0x98) = v[0];
    *(f32*)(s + 0x9C) = v[1];
    *(f32*)(s + 0xA0) = v[2];
    *(f32*)(s + 0xA8) = lbl_1_rodata_15D48 / divisor;
    *(f32*)(s + 0xAC) = lbl_1_rodata_15D4C;
}

extern "C" void fn_1_FEA50(void* self) {
    char* s = (char*)self;
    f32 k0 = lbl_1_rodata_15D48;
    f32 k1 = lbl_1_rodata_15D4C;
    if (!(*(f32*)(s + 0xAC) < k0)) {
        return;
    }

    // Progress advances by a rate taken from the timing context (u32 at +8
    // of the context's +4 block, converted with the 2^52 trick in retail).
    char* p = (char*)lbl_1_bss_84C0;
    char* q = *(char**)(p + 4);
    f32 ac = *(f32*)(s + 0xA8) * (lbl_1_rodata_15D50 * (f32)*(u32*)(q + 8)) + *(f32*)(s + 0xAC);
    if (ac > k0) {
        ac = k0;
    }
    *(f32*)(s + 0xAC) = ac;

    f32 a4 = *(f32*)(s + 0xA4);
    if (k1 == a4) {
        f32 out[3];
        fn_800AD840(out, s + 0x8C, s + 0x98, ac);
        fn_1_ED0E8(self, out);
        return;
    }
    if (k0 == ac) {
        f32 v[3] = {*(f32*)(s + 0x98), *(f32*)(s + 0x9C), *(f32*)(s + 0xA0)};
        fn_1_ED0E8(self, v);
        return;
    }

    f32 p0x = *(f32*)(s + 0x8C);
    f32 p0y = *(f32*)(s + 0x90);
    f32 p0z = *(f32*)(s + 0x94);
    f32 dx = *(f32*)(s + 0x98) - p0x;
    f32 dy = *(f32*)(s + 0x9C) - p0y;
    f32 dz = *(f32*)(s + 0xA0) - p0z;
    f32 len2 = dz * dz + (dx * dx + dy * dy);
    f32 len = len2;
    if (len2 > k1) {
        len = sqrtf(len2);
    }
    f32 inv = k0 / len;
    f32 nx = dx * inv;
    f32 ny = dy * inv;
    f32 nz = dz * inv;
    f32 nl2 = nz * nz + (ny * ny + nx * nx);
    f32 nl = nl2;
    if (nl2 > k1) {
        nl = sqrtf(nl2);
    }
    f32 inv2 = k0 / nl;
    f32 travel = ac * len;

    // Scale of the sideways offset: eased in below a4, linear in the middle,
    // eased out near the end (the two ease curves meet at a4).
    f32 scale;
    if (travel < a4) {
        f32 q1 = travel / a4 - k0;
        scale = a4 * (k0 - q1 * q1);
    } else if (travel < len - a4) {
        scale = a4;
    } else {
        f32 q2 = k0 + (travel - len) / a4;
        scale = a4 * (k0 - q2 * q2);
    }

    f32 qx = p0x + (ny * inv2) * scale;
    f32 qy = p0y + ((-nx) * inv2) * scale;
    f32 qz = p0z + (nz * inv2) * scale;
    f32 e[3];
    e[0] = qx + nx * travel;
    e[1] = qy + ny * travel;
    e[2] = qz + nz * travel;
    fn_1_ED0E8(self, e);
}
