// Engine unit .text 0x800AAAA8..0x800ABAC4: quaternion/matrix conversion and
// interpolation helpers (matrix->quaternion, Euler->quaternion, quaternion->
// matrix, matrix->Euler clamp, quaternion slerp/nlerp, quaternion multiply,
// segment normalisation). Reconstructed from the retail disassembly (m2c draft
// cleaned up); every call's arguments were traced in the asm. The retail code
// is paired-single in places; this is the scalar equivalent.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

typedef igF32 f32;
typedef igF64 f64;
typedef igU32 u32;
typedef igS32 s32;

struct M44 {
    f32 m[16];
};

// x, y, z, w
struct V4 {
    f32 x, y, z, w;
};

extern "C" {
extern f32 lbl_801E7058;   // 0.0f
extern f32 lbl_801E705C;   // 1.0f
extern f32 lbl_801E7078;   // -1.0f
// MSL float entry points: argument and result go through f1 as doubles.
f64 cos(f64 x);
f64 sin(f64 x);
f64 fn_800821A8(f32 x);
f64 fn_800821C8(f32 y, f32 x);
void fn_800A66FC(M44* m);                        // identity matrix
void fn_800A768C(M44* m, s32 axis);              // axis rotation
void fn_800AD8E4(f32* out, f32* a, f32* m);      // vec3 through a 4x4
}

// retail inlines frsqrte + 3 Newton steps (fake_tgmath's sqrtf; including the
// header changes the code of this unit's other functions)
static inline f32 sqrt_approx(f32 x) {
    volatile f32 y;
    if (x > 0.0f) {
        f64 guess = __frsqrte(x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        y = (f32)(x * guess);
        return y;
    }
    return x;
}

// 4x4 rotation matrix -> quaternion, picking the largest diagonal element.
extern "C" void fn_800AAAA8(V4* q, const M44* m) {
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f5;
    f32 temp_f6;
    f32 temp_f7;
    f32 temp_f7_2;
    f32 temp_f7_3;
    f32 temp_f7_4;
    f32 var_f6;
    f32 var_f6_2;
    f32 var_f6_3;
    f32 var_f6_4;
    s32 var_r6;

    temp_f3 = m->m[0];
    temp_f4 = m->m[5];
    temp_f2 = m->m[10];
    temp_f5 = temp_f3 + temp_f4;
    temp_f6 = temp_f2 + temp_f5;
    // The asm takes the trace path when trace >= 0 (cror eq,gt,eq; bne).
    if (temp_f6 >= 0.0f) {
        var_f6 = 1.0f + temp_f6;
        var_f6 = sqrt_approx(var_f6);
        temp_f7 = 0.5f / var_f6;
        q->w = 0.5f * var_f6;
        q->x = temp_f7 * (m->m[9] - m->m[6]);
        q->y = temp_f7 * (m->m[2] - m->m[8]);
        q->z = temp_f7 * (m->m[4] - m->m[1]);
        return;
    }
    var_r6 = 0;
    if (temp_f4 > temp_f3) {
        var_r6 = 1;
    }
    if (temp_f2 > m->m[var_r6 * 5]) {
        var_r6 = 2;
    }
    switch (var_r6) {
    case 0:
        var_f6_2 = m->m[15] + (temp_f3 - (temp_f4 + temp_f2));
        var_f6_2 = sqrt_approx(var_f6_2);
        temp_f7_2 = 0.5f / var_f6_2;
        q->x = 0.5f * var_f6_2;
        q->y = temp_f7_2 * (m->m[1] + m->m[4]);
        q->z = temp_f7_2 * (m->m[8] + m->m[2]);
        q->w = temp_f7_2 * (m->m[9] - m->m[6]);
        return;
    case 1:
        var_f6_3 = m->m[15] + (temp_f4 - (temp_f2 + temp_f3));
        var_f6_3 = sqrt_approx(var_f6_3);
        temp_f7_3 = 0.5f / var_f6_3;
        q->y = 0.5f * var_f6_3;
        q->z = temp_f7_3 * (m->m[6] + m->m[9]);
        q->x = temp_f7_3 * (m->m[1] + m->m[4]);
        q->w = temp_f7_3 * (m->m[2] - m->m[8]);
        return;
    case 2:
        var_f6_4 = m->m[15] + (temp_f2 - temp_f5);
        var_f6_4 = sqrt_approx(var_f6_4);
        temp_f7_4 = 0.5f / var_f6_4;
        q->z = 0.5f * var_f6_4;
        q->x = temp_f7_4 * (m->m[8] + m->m[2]);
        q->y = temp_f7_4 * (m->m[6] + m->m[9]);
        q->w = temp_f7_4 * (m->m[4] - m->m[1]);
        return;
    }
}

// Euler x/y/z (radians) -> quaternion, half angles.
extern "C" void fn_800AAE38(V4* q, f32 farg0, f32 farg1, f32 farg2) {
    f32 temp_f25;
    f32 temp_f26;
    f32 temp_f27;
    f32 temp_f27_2;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f5;
    f32 temp_f6;
    f32 temp_f7;

    temp_f27 = 0.5f * -farg0;
    temp_f31 = (f32) cos(temp_f27);
    temp_f26 = 0.5f * -farg1;
    temp_f30 = (f32) cos(temp_f26);
    temp_f25 = 0.5f * -farg2;
    temp_f29 = (f32) cos(temp_f25);
    temp_f28 = (f32) sin(temp_f27);
    temp_f27_2 = (f32) sin(temp_f26);
    temp_f5 = (f32) sin(temp_f25);
    temp_f7 = temp_f28 * temp_f5;
    temp_f6 = temp_f31 * temp_f29;
    q->x = (temp_f29 * (temp_f28 * temp_f30)) + (temp_f5 * (temp_f31 * temp_f27_2));
    q->y = (temp_f27_2 * temp_f6) - (temp_f30 * temp_f7);
    q->z = (temp_f30 * (temp_f5 * temp_f31)) + (temp_f27_2 * (temp_f29 * temp_f28));
    q->w = (temp_f30 * temp_f6) - (temp_f27_2 * temp_f7);
}

// Quaternion -> full 4x4 matrix (identity in the last row and column).
extern "C" void fn_800AAF98(const V4* q, M44* out) {
    f32 temp_f10;
    f32 temp_f11;
    f32 temp_f12;
    f32 temp_f13;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 temp_f7;
    f32 temp_f7_2;
    f32 temp_f8;
    f32 temp_f9;

    temp_f7 = q->y;
    temp_f1 = q->z;
    temp_f3 = 2.0f * temp_f7;
    temp_f2 = q->x;
    temp_f9 = 2.0f * temp_f1;
    temp_f6 = q->w;
    temp_f8 = 2.0f * temp_f2;
    temp_f31 = temp_f3 * temp_f7;
    temp_f30 = temp_f9 * temp_f1;
    temp_f4 = temp_f9 * temp_f6;
    temp_f10 = temp_f3 * temp_f6;
    temp_f12 = temp_f3 * temp_f2;
    temp_f11 = temp_f8 * temp_f2;
    temp_f13 = temp_f9 * temp_f2;
    out->m[0] = 1.0f - (temp_f31 + temp_f30);
    out->m[1] = temp_f12 - temp_f4;
    temp_f6_2 = temp_f8 * temp_f6;
    temp_f7_2 = temp_f9 * temp_f7;
    out->m[2] = temp_f13 + temp_f10;
    out->m[4] = temp_f12 + temp_f4;
    out->m[5] = 1.0f - (temp_f11 + temp_f30);
    out->m[6] = temp_f7_2 - temp_f6_2;
    out->m[8] = temp_f13 - temp_f10;
    out->m[9] = temp_f7_2 + temp_f6_2;
    out->m[10] = 1.0f - (temp_f11 + temp_f31);
    out->m[3] = 0.0f;
    out->m[7] = 0.0f;
    out->m[11] = 0.0f;
    out->m[12] = 0.0f;
    out->m[13] = 0.0f;
    out->m[14] = 0.0f;
    out->m[15] = 1.0f;
}

// Quaternion -> 3x3 matrix (only the nine rotation elements are written).
extern "C" void fn_800AB090(const V4* q, M44* out) {
    f32 temp_f10;
    f32 temp_f11;
    f32 temp_f12;
    f32 temp_f13;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 temp_f7;
    f32 temp_f8;
    f32 temp_f9;

    temp_f6 = q->y;
    temp_f2 = q->z;
    temp_f3 = 2.0f * temp_f6;
    temp_f1 = q->x;
    temp_f8 = 2.0f * temp_f2;
    temp_f5 = q->w;
    temp_f7 = 2.0f * temp_f1;
    temp_f13 = temp_f3 * temp_f6;
    temp_f31 = temp_f8 * temp_f2;
    temp_f2_2 = temp_f8 * temp_f5;
    temp_f11 = temp_f3 * temp_f1;
    temp_f9 = temp_f3 * temp_f5;
    temp_f10 = temp_f7 * temp_f1;
    temp_f12 = temp_f8 * temp_f1;
    out->m[0] = 1.0f - (temp_f13 + temp_f31);
    temp_f5_2 = temp_f7 * temp_f5;
    out->m[1] = temp_f11 - temp_f2_2;
    temp_f6_2 = temp_f8 * temp_f6;
    out->m[2] = temp_f12 + temp_f9;
    out->m[4] = temp_f11 + temp_f2_2;
    out->m[5] = 1.0f - (temp_f10 + temp_f31);
    out->m[6] = temp_f6_2 - temp_f5_2;
    out->m[8] = temp_f12 - temp_f9;
    out->m[9] = temp_f6_2 + temp_f5_2;
    out->m[10] = 1.0f - (temp_f10 + temp_f13);
}

// Rotation matrix for one axis -> Euler angles (asin of -m[2], then atan2
// pairs; the middle angle is clamped to [-1, 1]).
extern "C" void fn_800AB150(s32 axis, f32* outA, f32* outB, f32* outC) {
    M44 m;
    f32 var_f1;
    f32 var_f2;

    fn_800A66FC(&m);
    fn_800A768C(&m, axis);
    var_f2 = -1.0f;
    var_f1 = -m.m[2];
    if (var_f1 > -1.0f) {
        var_f2 = var_f1;
    }
    if (var_f2 < 1.0f) {
        if (var_f1 <= -1.0f) {
            var_f1 = -1.0f;
        }
    } else {
        var_f1 = 1.0f;
    }
    *outB = (f32) fn_800821A8(var_f1);
    if ((f32) cos(*outB) != 0.0f) {
        *outA = (f32) fn_800821C8(m.m[6], m.m[10]);
        *outC = (f32) fn_800821C8(m.m[1], m.m[0]);
        return;
    }
    *outB = (f32) fn_800821C8(m.m[4], m.m[5]);
    *outC = 0.0f;
}

// Quaternion nlerp/slerp: flips b onto a's hemisphere, then uses a degree-6
// polynomial in the angle for the weight when the quaternions are far apart.
extern "C" void fn_800AB260(V4* out, const V4* a, const V4* b, f32 farg0) {
    f32 temp_f10;
    f32 temp_f11;
    f32 temp_f12;
    f32 temp_f12_2;
    f32 temp_f12_3;
    f32 temp_f13;
    f32 temp_f19;
    f32 temp_f31;
    f32 var_f11;
    f32 var_f6;
    f32 var_f7;
    f32 var_f8;
    f32 var_f9;

    var_f7 = b->y;
    temp_f10 = a->x;
    var_f6 = b->x;
    var_f8 = b->z;
    var_f9 = b->w;
    var_f11 = (a->w * var_f9) + ((a->z * var_f8) + ((temp_f10 * var_f6) + (a->y * var_f7)));
    if (var_f11 < 0.0f) {
        var_f11 = -var_f11;
        var_f6 *= -1.0f;
        var_f7 *= -1.0f;
        var_f8 *= -1.0f;
        var_f9 *= -1.0f;
    }
    if ((1.0f - var_f11) > 0.08f) {
        temp_f12 = var_f11 * var_f11;
        temp_f13 = temp_f12 * var_f11;
        temp_f31 = farg0 * farg0;
        temp_f19 = farg0 * temp_f31;
        temp_f11 = 0.99863404f + ((0.0014658537f * temp_f13) + -((0.004032632f * temp_f12) - ((0.003932726f * var_f11) + ((0.43604252f * temp_f19) + -((0.05336862f * temp_f13 * temp_f19) - ((0.20214467f * temp_f12 * temp_f19) + -((0.58481854f * var_f11 * temp_f19) - -((1.4825481f * temp_f31) - ((0.35503235f * temp_f13 * temp_f31) + -((1.1350006f * temp_f12 * temp_f31) - ((2.2625163f * var_f11 * temp_f31) + ((0.04650554f * farg0) + -((0.30166376f * temp_f13 * farg0) - ((-1.6776977f * var_f11 * farg0) + (0.9328559f * temp_f12 * farg0)))))))))))))));
        temp_f12_2 = ((0.0014658504f * temp_f13) + -((0.004032634f * temp_f12) - ((0.0039327317f * var_f11) + -((0.4360425f * temp_f19) - ((0.053369258f * temp_f13 * temp_f19) + -((0.20214564f * temp_f12 * temp_f19) - ((0.58481884f * var_f11 * temp_f19) + -((0.17442055f * temp_f31) - ((0.19492556f * temp_f13 * temp_f31) + -((0.5285651f * temp_f12 * temp_f31) - ((0.5080601f * var_f11 * temp_f31) + ((1.610463f * farg0) + -((0.24829479f * temp_f13 * farg0) - ((-1.0928789f * var_f11 * farg0) + (0.7307107f * temp_f12 * farg0))))))))))))))) - 0.0013659477f;
        out->x = (temp_f11 * temp_f10) + (temp_f12_2 * var_f6);
        out->y = (temp_f11 * a->y) + (temp_f12_2 * var_f7);
        out->z = (temp_f11 * a->z) + (temp_f12_2 * var_f8);
        out->w = (temp_f11 * a->w) + (temp_f12_2 * var_f9);
        return;
    }
    temp_f12_3 = 1.0f - farg0;
    out->x = (temp_f12_3 * temp_f10) + (farg0 * var_f6);
    out->y = (temp_f12_3 * a->y) + (farg0 * var_f7);
    out->z = (temp_f12_3 * a->z) + (farg0 * var_f8);
    out->w = (temp_f12_3 * a->w) + (farg0 * var_f9);
}

// Quaternion lerp with the hemisphere flip (the short-angle variant).
extern "C" void fn_800AB678(V4* out, const V4* a, const V4* b, f32 farg0) {
    f32 temp_f10;
    f32 temp_f7;
    f32 var_f5;
    f32 var_f7;
    f32 var_f8;
    f32 var_f9;

    var_f7 = b->y;
    temp_f10 = a->x;
    var_f5 = b->x;
    var_f8 = b->z;
    var_f9 = b->w;
    if (((a->w * var_f9) + ((a->z * var_f8) + ((temp_f10 * var_f5) + (a->y * var_f7)))) < 0.0f) {
        var_f5 *= -1.0f;
        var_f7 *= -1.0f;
        var_f8 *= -1.0f;
        var_f9 *= -1.0f;
    }
    temp_f7 = 1.0f - farg0;
    out->x = (temp_f7 * temp_f10) + (farg0 * var_f5);
    out->y = (temp_f7 * a->y) + (farg0 * var_f7);
    out->z = (temp_f7 * a->z) + (farg0 * var_f8);
    out->w = (temp_f7 * a->w) + (farg0 * var_f9);
}

// Quaternion product out = a * b.
extern "C" void fn_800AB71C(V4* out, const V4* a, const V4* b) {
    f32 temp_f0;
    f32 temp_f10;
    f32 temp_f11;
    f32 temp_f12;
    f32 temp_f13;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f5;
    f32 temp_f6;
    f32 temp_f8;
    f32 temp_f9;

    temp_f13 = a->z;
    temp_f8 = a->x;
    temp_f12 = b->y;
    temp_f30 = b->x;
    temp_f31 = a->y;
    temp_f9 = a->w;
    temp_f11 = b->z;
    temp_f6 = (temp_f8 + temp_f13) * (temp_f30 + temp_f12);
    temp_f29 = b->w;
    temp_f10 = (temp_f8 - temp_f13) * (temp_f30 - temp_f12);
    temp_f28 = (temp_f9 + temp_f31) * (temp_f29 - temp_f11);
    temp_f5 = temp_f6 - temp_f10;
    temp_f0 = (temp_f9 - temp_f31) * (temp_f29 + temp_f11);
    out->x = -((0.5f * (temp_f0 + (temp_f28 + (temp_f6 + temp_f10)))) - ((temp_f9 + temp_f8) * (temp_f29 + temp_f30)));
    out->y = (0.5f * ((temp_f28 + temp_f5) - temp_f0)) + ((temp_f9 - temp_f8) * (temp_f12 + temp_f11));
    out->z = (0.5f * (temp_f0 + (temp_f5 - temp_f28))) + ((temp_f31 + temp_f13) * (temp_f29 - temp_f30));
    out->w = (0.5f * (temp_f0 + (temp_f28 + (-temp_f6 - temp_f10)))) + ((temp_f13 - temp_f31) * (temp_f12 - temp_f11));
}

// Segment helper: stores the start point, the delta to the end point and its
// length, then normalises the delta when it is long enough.
extern "C" void fn_800AB840(f32* out, const f32* a, const f32* b) {
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_6;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f3;
    f32 temp_f4;
    f32 var_f4;

    temp_f1 = a[0];
    temp_f2 = a[1];
    out[2] = temp_f1;
    temp_f4 = a[2];
    out[3] = temp_f2;
    out[4] = temp_f4;
    out[5] = b[0] - temp_f1;
    out[6] = b[1] - temp_f2;
    out[7] = b[2] - temp_f4;
    temp_f2_2 = out[5];
    temp_f1_2 = out[6];
    temp_f3 = out[7];
    var_f4 = (temp_f3 * temp_f3) + ((temp_f2_2 * temp_f2_2) + (temp_f1_2 * temp_f1_2));
    var_f4 = sqrt_approx(var_f4);
    out[8] = var_f4;
    temp_f2_3 = out[8];
    if (temp_f2_3 > 0.0000005f) {
        temp_f1_6 = 1.0f / temp_f2_3;
        out[5] = out[5] * temp_f1_6;
        out[6] = out[6] * temp_f1_6;
        out[7] = out[7] * temp_f1_6;
    }
}

// Transforms the segment's direction by the matrix and re-normalises.
extern "C" void fn_800AB954(M44* self, const M44* arg1) {
    struct { f32 spC; f32 sp10; f32 sp14; } atC; // contiguous in retail, read through its address
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_6;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f3;
    f32 var_f4;

    temp_f2 = self->m[8];
    atC.spC = (temp_f2 * self->m[5]) + self->m[2];
    atC.sp10 = (temp_f2 * self->m[6]) + self->m[3];
    temp_f1 = self->m[7];
    atC.sp14 = (temp_f2 * temp_f1) + self->m[4];
    fn_800AD8E4(&self->m[2], &self->m[2], (f32*) arg1);
    fn_800AD8E4(&atC.spC, &atC.spC, (f32*) arg1);
    self->m[5] = atC.spC - self->m[2];
    self->m[6] = atC.sp10 - self->m[3];
    self->m[7] = atC.sp14 - self->m[4];
    temp_f2_2 = self->m[5];
    temp_f1_2 = self->m[6];
    temp_f3 = self->m[7];
    var_f4 = (temp_f3 * temp_f3) + ((temp_f2_2 * temp_f2_2) + (temp_f1_2 * temp_f1_2));
    var_f4 = sqrt_approx(var_f4);
    temp_f1_6 = 1.0f / var_f4;
    self->m[5] = self->m[5] * temp_f1_6;
    self->m[6] = self->m[6] * temp_f1_6;
    self->m[7] = self->m[7] * temp_f1_6;
    self->m[8] = var_f4;
}
