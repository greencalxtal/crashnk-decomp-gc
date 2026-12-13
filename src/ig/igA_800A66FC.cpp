// Engine unit .text 0x800A66FC..0x800A70D8: 4x4 matrix helpers - identity and
// translation, transpose, multiply (paired-single in retail), all-close test,
// 16-float copy, and the matrix/vector translate and scale operations
// (12 functions). Reconstructed from the retail disassembly; every call's
// arguments were traced in the asm. Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

typedef igF32 f32;
typedef igS32 s32;

struct M44 {
    f32 m[16];
};

struct V3 {
    f32 x, y, z;
};

extern "C" {
extern f32 lbl_801E7008;  // 1.0f
extern f32 lbl_801E700C;  // 0.0f
extern f32 lbl_801E7010;  // comparison epsilon
}

extern "C" void fn_800A66FC(M44* m);
extern "C" void fn_800A6E3C(M44* dst, M44* src);

// Identity matrix.
extern "C" void fn_800A66FC(M44* m) {
    m->m[0] = lbl_801E7008;
    m->m[1] = lbl_801E700C;
    m->m[2] = lbl_801E700C;
    m->m[3] = lbl_801E700C;
    m->m[4] = lbl_801E700C;
    m->m[5] = lbl_801E7008;
    m->m[6] = lbl_801E700C;
    m->m[7] = lbl_801E700C;
    m->m[8] = lbl_801E700C;
    m->m[9] = lbl_801E700C;
    m->m[10] = lbl_801E7008;
    m->m[11] = lbl_801E700C;
    m->m[12] = lbl_801E700C;
    m->m[13] = lbl_801E700C;
    m->m[14] = lbl_801E700C;
    m->m[15] = lbl_801E7008;
}

// Transpose in place.
extern "C" void fn_800A6750(M44* m) {
    M44 t;
    t.m[0] = m->m[0];
    t.m[1] = m->m[4];
    t.m[2] = m->m[8];
    t.m[3] = m->m[12];
    t.m[4] = m->m[1];
    t.m[5] = m->m[5];
    t.m[6] = m->m[9];
    t.m[7] = m->m[13];
    t.m[8] = m->m[2];
    t.m[9] = m->m[6];
    t.m[10] = m->m[10];
    t.m[11] = m->m[14];
    t.m[12] = m->m[3];
    t.m[13] = m->m[7];
    t.m[14] = m->m[11];
    t.m[15] = m->m[15];
    fn_800A6E3C(m, &t);
}

// out = a * b.
extern "C" void fn_800A67F4(M44* out, M44* a, M44* b) {
    for (s32 i = 0; i < 4; i++) {
        for (s32 j = 0; j < 4; j++) {
            f32 sum = 0.0f;
            for (s32 k = 0; k < 4; k++)
                sum += a->m[i * 4 + k] * b->m[k * 4 + j];
            out->m[i * 4 + j] = sum;
        }
    }
}

// m = b * m.
extern "C" void fn_800A68D8(M44* m, M44* b) {
    M44 t;
    for (s32 i = 0; i < 4; i++) {
        for (s32 j = 0; j < 4; j++) {
            f32 sum = 0.0f;
            for (s32 k = 0; k < 4; k++)
                sum += b->m[j * 4 + k] * m->m[k * 4 + i];
            t.m[j * 4 + i] = sum;
        }
    }
    fn_800A6E3C(m, &t);
}

static inline f32 fabs_(f32 x) {
    union {
        f32 f;
        igU32 u;
    } v;
    v.f = x;
    v.u &= 0x7FFFFFFF;
    return v.f;
}

// True when every component differs by less than the epsilon.
extern "C" int fn_800A69EC(M44* a, M44* b) {
    f32 eps = lbl_801E7010;
    return fabs_(b->m[0] - a->m[0]) < eps && fabs_(b->m[1] - a->m[1]) < eps
        && fabs_(b->m[2] - a->m[2]) < eps && fabs_(b->m[3] - a->m[3]) < eps
        && fabs_(b->m[4] - a->m[4]) < eps && fabs_(b->m[5] - a->m[5]) < eps
        && fabs_(b->m[6] - a->m[6]) < eps && fabs_(b->m[7] - a->m[7]) < eps
        && fabs_(b->m[8] - a->m[8]) < eps && fabs_(b->m[9] - a->m[9]) < eps
        && fabs_(b->m[10] - a->m[10]) < eps && fabs_(b->m[11] - a->m[11]) < eps
        && fabs_(b->m[12] - a->m[12]) < eps && fabs_(b->m[13] - a->m[13]) < eps
        && fabs_(b->m[14] - a->m[14]) < eps && fabs_(b->m[15] - a->m[15]) < eps;
}

// 16-float copy (paired-single in retail).
extern "C" void fn_800A6E3C(M44* dst, M44* src) {
    for (s32 i = 0; i < 16; i++)
        dst->m[i] = src->m[i];
}

// Identity with the translation column set from t.
extern "C" void fn_800A6E80(M44* m, V3* t) {
    f32 zero = lbl_801E700C;
    f32 one = lbl_801E7008;
    m->m[0] = one;
    m->m[1] = zero;
    m->m[2] = zero;
    m->m[3] = zero;
    m->m[4] = zero;
    m->m[5] = one;
    m->m[6] = zero;
    m->m[7] = zero;
    m->m[8] = zero;
    m->m[9] = zero;
    m->m[10] = one;
    m->m[11] = zero;
    m->m[12] = t->x;
    m->m[13] = t->y;
    m->m[14] = t->z;
    m->m[15] = one;
}

// Set the translation column.
extern "C" void fn_800A6EE0(M44* m, V3* t) {
    m->m[12] = t->x;
    m->m[13] = t->y;
    m->m[14] = t->z;
}

// Read the translation column.
extern "C" void fn_800A6EFC(M44* m, V3* t) {
    t->x = m->m[12];
    t->y = m->m[13];
    t->z = m->m[14];
}

// Translation column += m * (v, 1).
extern "C" void fn_800A6F18(M44* m, V3* v) {
    f32 x = v->x;
    f32 y = v->y;
    f32 z = v->z;
    m->m[12] += m->m[0] * x + m->m[4] * y + m->m[8] * z;
    m->m[13] += m->m[1] * x + m->m[5] * y + m->m[9] * z;
    m->m[14] += m->m[2] * x + m->m[6] * y + m->m[10] * z;
    m->m[15] += m->m[3] * x + m->m[7] * y + m->m[11] * z;
}

// Scale each row's xyz by the w component times v.
extern "C" void fn_800A6FB8(M44* m, V3* v) {
    f32 x = v->x;
    f32 y = v->y;
    f32 z = v->z;
    for (s32 i = 0; i < 4; i++) {
        f32 w = m->m[i * 4 + 3];
        m->m[i * 4 + 0] += w * x;
        m->m[i * 4 + 1] += w * y;
        m->m[i * 4 + 2] += w * z;
    }
}

// Identity, then scale the diagonal by t.
#pragma dont_inline on
extern "C" void fn_800A7088(M44* m, V3* t) {
    fn_800A66FC(m);
    f32 x = t->x;
    f32 y = t->y;
    m->m[0] = x;
    f32 z = t->z;
    m->m[5] = y;
    m->m[10] = z;
}
#pragma dont_inline off
