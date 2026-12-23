// Engine unit .text 0x800A82D4..0x800A8D18: 4x4 matrix inverse (adjugate +
// determinant driver), and a Gram-Schmidt orthonormalisation that writes the
// upper-triangular factor of the input's 3x3 part. Reconstructed from the
// retail disassembly (m2c draft cleaned up); every call's arguments were
// traced in the asm. The retail code is paired-single in places; this is the
// scalar equivalent.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

typedef igF32 f32;
typedef igU32 u32;
typedef igU8 u8;
typedef igS32 s32;

struct M44 {
    f32 m[16];
};

struct V3 {
    f32 x, y, z;
};

static inline f32 fabsf_(f32 x) {
    union {
        f32 f;
        u32 u;
    } v;
    v.f = x;
    v.u &= 0x7FFFFFFF;
    return v.f;
}

// Square root without libm (the retail DOL has no sqrtf symbol): the retail
// code inlines frsqrte plus Newton steps. Bit-hack estimate, then Newton.
static inline f32 sqrt_approx(f32 x) {
    union {
        f32 f;
        u32 u;
    } v;
    v.f = x;
    v.u = 0x1FBD1DF5 + (v.u >> 1);
    f32 y = v.f;
    y = 0.5f * (y + x / y);
    y = 0.5f * (y + x / y);
    y = 0.5f * (y + x / y);
    y = 0.5f * (y + x / y);
    return y;
}

extern "C" {
extern f32 __float_min;    // FLT_MIN, determinant epsilon
extern s32 lbl_802339D8;   // inverse-success status word
extern s32 lbl_802339DC;   // inverse-failure status word
void fn_800A66FC(M44* m);                  // identity matrix
void fn_800AD72C(V3* out, V3* a, V3* b);   // cross product
}

// Computes the adjugate of `in` into `out` (the first argument is not read by
// the retail code; kept for the call shape).
extern "C" void fn_800A83BC(M44* unused, const M44* in, M44* out) {
    f32 sp30;
    f32 sp28;
    f32 sp20;
    f32 sp18;
    f32 sp10;
    f32 sp8;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f10;
    f32 temp_f11;
    f32 temp_f12;
    f32 temp_f13;
    f32 temp_f14;
    f32 temp_f15;
    f32 temp_f16;
    f32 temp_f18;
    f32 temp_f19;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f20;
    f32 temp_f21;
    f32 temp_f21_2;
    f32 temp_f22;
    f32 temp_f27;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f5;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 temp_f7;
    f32 temp_f8;
    f32 temp_f8_2;
    f32 temp_f9;
    f32 temp_f9_2;

    temp_f28 = in->m[11];
    temp_f21 = in->m[12];
    temp_f10 = in->m[13];
    temp_f31 = in->m[14];
    temp_f9 = in->m[9];
    temp_f27 = in->m[15];
    temp_f13 = in->m[10];
    temp_f12 = in->m[6];
    temp_f16 = (temp_f9 * temp_f27) - (temp_f10 * temp_f28);
    temp_f6 = in->m[8];
    temp_f11 = in->m[2];
    temp_f22 = (temp_f13 * temp_f27) - (temp_f31 * temp_f28);
    temp_f2 = (temp_f6 * temp_f27) - (temp_f21 * temp_f28);
    temp_f5 = in->m[4];
    temp_f15 = (temp_f6 * temp_f31) - (temp_f21 * temp_f13);
    temp_f8 = in->m[5];
    temp_f29 = in->m[7];
    temp_f4 = in->m[0];
    temp_f7 = in->m[1];
    temp_f30 = in->m[3];
    temp_f0 = (temp_f5 * temp_f27) - (temp_f21 * temp_f29);
    sp10 = temp_f21 * temp_f8;
    temp_f14 = (temp_f9 * temp_f31) - (temp_f10 * temp_f13);
    sp18 = temp_f7 * temp_f0;
    out->m[0] = (temp_f29 * temp_f14) + ((temp_f8 * temp_f22) - (temp_f12 * temp_f16));
    sp20 = temp_f9 * temp_f12;
    temp_f19 = (temp_f6 * temp_f10) - (temp_f21 * temp_f9);
    out->m[4] = -((temp_f29 * temp_f15) + ((temp_f5 * temp_f22) - (temp_f12 * temp_f2)));
    sp8 = temp_f31 * temp_f29;
    out->m[8] = (temp_f29 * temp_f19) + ((temp_f5 * temp_f16) - (temp_f8 * temp_f2));
    temp_f1 = (temp_f8 * temp_f27) - (temp_f10 * temp_f29);
    out->m[12] = -((temp_f12 * temp_f19) + ((temp_f5 * temp_f14) - (temp_f8 * temp_f15)));
    temp_f21_2 = (temp_f12 * temp_f27) - sp8;
    sp30 = temp_f9 * temp_f29;
    temp_f2_2 = (temp_f5 * temp_f31) - (temp_f21 * temp_f12);
    out->m[1] = -((temp_f30 * temp_f14) + ((temp_f7 * temp_f22) - (temp_f11 * temp_f16)));
    sp28 = temp_f13 * temp_f29;
    out->m[5] = (temp_f30 * temp_f15) + ((temp_f4 * temp_f22) - (temp_f11 * temp_f2));
    out->m[9] = -((temp_f30 * temp_f19) + ((temp_f4 * temp_f16) - (temp_f7 * temp_f2)));
    temp_f3 = (temp_f8 * temp_f28) - sp30;
    temp_f20 = (temp_f8 * temp_f31) - (temp_f10 * temp_f12);
    out->m[13] = (temp_f11 * temp_f19) + ((temp_f4 * temp_f14) - (temp_f7 * temp_f15));
    temp_f18 = (temp_f5 * temp_f10) - sp10;
    temp_f0_2 = (temp_f12 * temp_f28) - sp28;
    out->m[2] = (temp_f30 * temp_f20) + ((temp_f7 * temp_f21_2) - (temp_f11 * temp_f1));
    temp_f1_2 = (temp_f8 * temp_f13) - sp20;
    out->m[6] = -((temp_f30 * temp_f2_2) + ((temp_f4 * temp_f21_2) - (temp_f11 * temp_f0)));
    out->m[10] = (temp_f30 * temp_f18) + ((temp_f4 * temp_f1) - sp18);
    out->m[14] = -((temp_f11 * temp_f18) + ((temp_f4 * temp_f20) - (temp_f7 * temp_f2_2)));
    out->m[3] = -((temp_f30 * temp_f1_2) + ((temp_f7 * temp_f0_2) - (temp_f11 * temp_f3)));
    temp_f6_2 = (temp_f5 * temp_f28) - (temp_f6 * temp_f29);
    temp_f8_2 = (temp_f5 * temp_f13) - (temp_f6 * temp_f12);
    temp_f9_2 = (temp_f5 * temp_f9) - (temp_f6 * temp_f8);
    out->m[7] = (temp_f30 * temp_f8_2) + ((temp_f4 * temp_f0_2) - (temp_f11 * temp_f6_2));
    out->m[11] = -((temp_f30 * temp_f9_2) + ((temp_f4 * temp_f3) - (temp_f7 * temp_f6_2)));
    out->m[15] = (temp_f11 * temp_f9_2) + ((temp_f4 * temp_f1_2) - (temp_f7 * temp_f8_2));
}

// Determinant of the 4x4 matrix, cofactor expansion fully inlined by mwcc.
extern "C" f32 fn_800A8708(const M44* m) {
    f32 temp_f0;
    f32 temp_f10;
    f32 temp_f11;
    f32 temp_f11_2;
    f32 temp_f12;
    f32 temp_f13;
    f32 temp_f1;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f4;
    f32 temp_f5;
    f32 temp_f6;
    f32 temp_f7;
    f32 temp_f7_2;
    f32 temp_f8;
    f32 temp_f9;

    temp_f1 = m->m[11];
    temp_f5 = m->m[12];
    temp_f30 = m->m[13];
    temp_f29 = m->m[14];
    temp_f13 = m->m[8];
    temp_f7_2 = m->m[15];
    temp_f6 = m->m[10];
    temp_f11_2 = m->m[9];
    temp_f4 = (temp_f13 * temp_f7_2) - (temp_f5 * temp_f1);
    temp_f0 = m->m[6];
    temp_f10 = (temp_f11_2 * temp_f7_2) - (temp_f30 * temp_f1);
    temp_f12 = m->m[4];
    temp_f7 = (temp_f6 * temp_f7_2) - (temp_f29 * temp_f1);
    temp_f31 = m->m[5];
    temp_f8 = (temp_f13 * temp_f29) - (temp_f5 * temp_f6);
    temp_f28 = m->m[7];
    temp_f11 = (temp_f11_2 * temp_f29) - (temp_f30 * temp_f6);
    temp_f9 = (temp_f13 * temp_f30) - (temp_f5 * temp_f11_2);
    return -((m->m[3] * ((temp_f0 * temp_f9) + ((temp_f12 * temp_f11) - (temp_f31 * temp_f8)))) -
             ((m->m[2] * ((temp_f28 * temp_f9) + ((temp_f12 * temp_f10) - (temp_f31 * temp_f4)))) +
              ((m->m[0] * ((temp_f28 * temp_f11) + ((temp_f31 * temp_f7) - (temp_f0 * temp_f10)))) -
               (m->m[1] * ((temp_f28 * temp_f8) + ((temp_f12 * temp_f7) - (temp_f0 * temp_f4)))))));
}

// Gram-Schmidt: normalises the three 3-vectors in the columns of the 4x4
// (offsets 0/4/8, 16/20/24, 32/36/40), divides through by m[15] first, and
// writes the upper-triangular factor back into out (only out[0], [4], [5],
// [8], [9], [10] are written; out is first reset to identity when `reset`).
extern "C" void fn_800A8804(const M44* in, M44* out, u8 reset) {
    V3 cross;
    f32 sp30;
    f32 sp2C;
    f32 sp28;
    f32 sp24;
    f32 sp20;
    f32 sp1C;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f1_9;
    f32 temp_f25;
    f32 temp_f26;
    f32 temp_f27;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f2;
    f32 temp_f2_8;
    f32 temp_f30;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f4_4;
    f32 temp_f4_5;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f5_3;
    f32 temp_f5_4;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 temp_f7;
    f32 temp_f7_2;
    f32 temp_f7_3;
    f32 temp_f7_4;
    f32 temp_f8;
    f32 temp_f9;
    f32 temp_f9_2;
    f32 var_f0;
    f32 var_f1;
    f32 var_f23;
    f32 var_f24;
    f32 var_f25;
    f32 var_f26;
    f32 var_f27;
    f32 var_f31;
    f32 var_f4;
    f32 var_f4_2;

    temp_f6 = in->m[4];
    temp_f7 = in->m[15];
    temp_f4 = in->m[5];
    temp_f3 = in->m[6];
    temp_f2 = in->m[8];
    temp_f1 = in->m[9];
    temp_f5 = in->m[10];
    sp28 = temp_f6;
    var_f27 = in->m[0];
    sp2C = temp_f4;
    var_f26 = in->m[1];
    sp30 = temp_f3;
    var_f25 = in->m[2];
    sp1C = temp_f2;
    sp20 = temp_f1;
    sp24 = temp_f5;
    if (temp_f7 != 1.0f) {
        temp_f7_2 = 1.0f / temp_f7;
        sp28 = temp_f6 * temp_f7_2;
        sp2C = temp_f4 * temp_f7_2;
        var_f27 *= temp_f7_2;
        var_f26 *= temp_f7_2;
        sp30 = temp_f3 * temp_f7_2;
        var_f25 *= temp_f7_2;
        sp1C = temp_f2 * temp_f7_2;
        sp20 = temp_f1 * temp_f7_2;
        sp24 = temp_f5 * temp_f7_2;
    }
    var_f0 = (var_f25 * var_f25) + ((var_f27 * var_f27) + (var_f26 * var_f26));
    if (var_f0 > 0.0f) {
        var_f1 = sqrt_approx(var_f0);
        sp18 = var_f1;
    } else {
        var_f1 = var_f0;
    }
    var_f24 = var_f1;
    if (var_f0 > 0.0f) {
        var_f0 = sqrt_approx(var_f0);
        spC = var_f0;
    }
    temp_f7_3 = 1.0f / var_f0;
    temp_f26 = var_f26 * temp_f7_3;
    temp_f27 = var_f27 * temp_f7_3;
    temp_f25 = var_f25 * temp_f7_3;
    temp_f30 = (temp_f25 * sp30) + ((temp_f27 * sp28) + (temp_f26 * sp2C));
    temp_f4_2 = -temp_f30;
    temp_f3_2 = (temp_f4_2 * temp_f27) + sp28;
    temp_f5_2 = (temp_f4_2 * temp_f26) + sp2C;
    temp_f4_3 = (temp_f4_2 * temp_f25) + sp30;
    sp28 = temp_f3_2;
    sp30 = temp_f4_3;
    sp2C = temp_f5_2;
    var_f4 = (temp_f4_3 * temp_f4_3) + ((temp_f3_2 * temp_f3_2) + (temp_f5_2 * temp_f5_2));
    if (var_f4 > 0.0f) {
        sp14 = sqrt_approx(var_f4);
        var_f4 = sp14;
    }
    var_f23 = var_f4;
    var_f4_2 = (sp30 * sp30) + ((sp28 * sp28) + (sp2C * sp2C));
    if (var_f4_2 > 0.0f) {
        sp8 = sqrt_approx(var_f4_2);
        var_f4_2 = sp8;
    }
    temp_f9 = 1.0f / var_f4_2;
    temp_f7_4 = sp2C * temp_f9;
    temp_f8 = sp28 * temp_f9;
    temp_f29 = (temp_f25 * sp24) + ((temp_f27 * sp1C) + (temp_f26 * sp20));
    temp_f6_2 = sp30 * temp_f9;
    sp2C = temp_f7_4;
    temp_f5_3 = -temp_f29;
    sp28 = temp_f8;
    sp30 = temp_f6_2;
    temp_f3_3 = (temp_f5_3 * temp_f26) + sp20;
    temp_f2_8 = (temp_f5_3 * temp_f25) + sp24;
    temp_f4_4 = (temp_f5_3 * temp_f27) + sp1C;
    sp20 = temp_f3_3;
    sp1C = temp_f4_4;
    sp24 = temp_f2_8;
    temp_f28 = (temp_f6_2 * temp_f2_8) + ((temp_f8 * temp_f4_4) + (temp_f7_4 * temp_f3_3));
    temp_f9_2 = -temp_f28;
    temp_f1_9 = (temp_f9_2 * temp_f8) + temp_f4_4;
    temp_f4_5 = (temp_f9_2 * temp_f6_2) + temp_f2_8;
    temp_f5_4 = (temp_f9_2 * temp_f7_4) + temp_f3_3;
    sp1C = temp_f1_9;
    sp20 = temp_f5_4;
    sp24 = temp_f4_5;
    var_f31 = (temp_f4_5 * temp_f4_5) + ((temp_f1_9 * temp_f1_9) + (temp_f5_4 * temp_f5_4));
    if (var_f31 > 0.0f) {
        sp10 = sqrt_approx(var_f31);
        var_f31 = sp10;
    }
    fn_800AD72C(&cross, (V3*) &sp28, (V3*) &sp1C);
    if (((temp_f25 * cross.z) + ((temp_f27 * cross.x) + (temp_f26 * cross.y))) < 0.0f) {
        var_f24 *= -1.0f;
        var_f23 *= -1.0f;
        var_f31 *= -1.0f;
    }
    if (reset != 0) {
        fn_800A66FC(out);
    }
    out->m[0] = var_f24;
    out->m[4] = temp_f30;
    out->m[5] = var_f23;
    out->m[8] = temp_f29;
    out->m[9] = temp_f28;
    out->m[10] = var_f31;
}

// Inverts src into dst; *status gets the success word, or the failure word
// when |det| < FLT_MIN (dst is then left untouched).
#pragma dont_inline on
extern "C" void fn_800A82D4(s32* status, M44* dst, const M44* src) {
    M44 adj;
    f32 det;
    f32 inv;
    u32 i;

    fn_800A83BC(dst, src, &adj);
    det = fn_800A8708(src);
    f32 adet;
    {
        union { f32 f; u32 u; } v;
        v.f = det;
        v.u &= 0x7FFFFFFF;
        adet = v.f;
    }
    if (adet < __float_min) {
        *status = lbl_802339DC;
        return;
    }
    inv = 1.0f / det;
    for (i = 0; i < 16; i++) {
        dst->m[i] = adj.m[i] * inv;
    }
    *status = lbl_802339D8;
}
#pragma dont_inline off
