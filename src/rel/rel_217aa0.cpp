// REL unit .text 0x217AA0..0x217DF8.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
//
// Per-frame VV effect/sound parameter update. A vector is produced by
// fn_800AD8E4 from arg0's +0x24 and arg1's +0x64; its length drives one
// integer output (200 * fn_80082228 of a clamped, scaled ratio) and a
// spherical pair of coordinates (63.5 + 63.5 * x/r, y/r) written when the
// xy length is above 0.001. The normalized vector is then projected on
// arg1's +0x4C/+0x50/+0x54 and arg0's +0x30/+0x34/+0x38 axes, and the final
// float is arg0's +0x1C times (343 - p) / (343 + q) times arg0's
// +0x54->+0x5C, clamped to [0, 4]. The square roots are the fake_tgmath
// inline (hardware rsqrt refined three times), like retail.
// Names are local placeholders: only offsets, call targets and constants are
// verified from retail.

#include "fake_tgmath.h"

typedef unsigned char u8;
typedef signed int s32;
typedef float f32;
typedef double f64;

extern "C" {
void fn_800AD8E4(f32* out, f32* a, f32* b);
f32 fn_80082228(f32 x);

extern f32 lbl_1_rodata_177F0;
extern f32 lbl_1_rodata_177F4;
extern f32 lbl_1_rodata_177F8;
extern f32 lbl_1_rodata_177FC;
extern f32 lbl_1_rodata_17800;
extern f32 lbl_1_rodata_17818;
extern f32 lbl_1_rodata_1781C;
extern f32 lbl_1_rodata_17820;
}

struct Sub08 {
    u8 pad00[0x10];
    f32 f10;  // 0x10
};

struct Sub54 {
    u8 pad00[0x5C];
    f32 f5C;  // 0x5C
};

struct Arg0 {
    u8 pad00[0x08];
    Sub08* f08;  // 0x08
    u8 pad0C[4];
    f32 f10;     // 0x10
    f32 f14;     // 0x14
    u8 pad18[0x04];
    f32 f1C;     // 0x1C
    u8 pad20[0x04];
    f32 f24[3];  // 0x24
    f32 f30;     // 0x30
    f32 f34;     // 0x34
    f32 f38;     // 0x38
    f32 f3C;     // 0x3C
    f32 f40;     // 0x40
    u8 pad44[0x10];
    Sub54* f54;  // 0x54
};

struct Arg1 {
    u8 pad00[0x4C];
    f32 f4C;     // 0x4C
    f32 f50;     // 0x50
    f32 f54;     // 0x54
    u8 pad58[0x04];
    f32 f5C;     // 0x5C
    u8 pad60[0x04];
    f32 f64[3];  // 0x64
};

extern "C" void fn_1_217AA0(Arg0* a, Arg1* b, s32* out0, s32* out1,
                           s32* out2, f32* out3) {
    f32 v[3];
    fn_800AD8E4(v, a->f24, b->f64);
    f32 len = sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);

    f32 lo = a->f3C;
    f32 hi = a->f40;
    f32 c = len;
    if (c < lo) {
        c = lo;
    }
    if (c > hi) {
        c = hi;
    }
    f32 ratio = (hi - c) * ((a->f10 * a->f14) * a->f08->f10) / (hi - lo);
    if (ratio < lbl_1_rodata_177F0) {
        ratio = lbl_1_rodata_177F0;
    }
    ratio = fn_80082228(ratio);
    *out0 = (s32) (lbl_1_rodata_177F4 * ratio);
    *out1 = 0x40;
    *out2 = 0x40;

    f32 rxy = sqrtf(v[0] * v[0] + v[1] * v[1]);
    if (rxy > lbl_1_rodata_17818) {
        f32 inv = lbl_1_rodata_1781C / rxy;
        *out1 = (s32) (lbl_1_rodata_177F8 * (v[0] * inv) + lbl_1_rodata_177F8);
        *out2 = (s32) (lbl_1_rodata_177F8 * (v[1] * inv) + lbl_1_rodata_177F8);
    }

    f32 f = a->f1C;
    if (len > lbl_1_rodata_17818) {
        f32 inv = lbl_1_rodata_1781C / len;
        f32 nx = v[0] * inv;
        f32 ny = v[1] * inv;
        f32 nz = v[2] * inv;
        v[0] = nx;
        v[1] = ny;
        v[2] = nz;
        f32 p = (ny * b->f50 + nx * b->f4C) + nz * b->f54;
        f32 q = (ny * a->f34 + nx * a->f30) + nz * a->f38;
        p = p * b->f5C;
        q = q * b->f5C;
        f = f * ((lbl_1_rodata_17820 - p) / (lbl_1_rodata_17820 + q));
    }

    f32 o = f * a->f54->f5C;
    if (o < lbl_1_rodata_17800) {
        o = lbl_1_rodata_17800;
    }
    if (o > lbl_1_rodata_177FC) {
        o = lbl_1_rodata_177FC;
    }
    *out3 = o;
}
