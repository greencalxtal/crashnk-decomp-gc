// Engine unit .text 0x800A7B64..0x800A82D4: builds a 4x4 basis matrix from a
// vector pair plus a translation vector, normalizing each basis vector with
// frsqrte + three Newton steps (fn_800A7B64 from p-q and s, fn_800A7F1C from
// -q and s). Reconstructed from the retail disassembly; every call's
// arguments were traced in the asm. Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

typedef igF32 f32;
typedef igF64 f64;
typedef igS32 s32;
typedef igU32 u32;

extern "C" {
extern void fn_800AD72C(f32* out, f32* a, f32* b);
}

struct M4 {
    f32 m[16];
};

// sqrt through frsqrte and three Newton steps, as retail inlines it.
static inline f32 sqrtApprox(f32 x) {
    f64 e = __frsqrte(x);
    e = 0.5 * e * -(x * (e * e) - 3.0);
    e = 0.5 * e * -(x * (e * e) - 3.0);
    e = 0.5 * e * -(x * (e * e) - 3.0);
    volatile f32 r = (f32)(x * e);
    return r;
}

// Normalizes v in place when its squared length is above FLT_MIN.
static inline void normalize3(f32* v) {
    f32 len2 = v[2] * v[2] + (v[0] * v[0] + v[1] * v[1]);
    if (len2 > 1.17549435e-38f) {
        if (len2 > 0.0f) len2 = sqrtApprox(len2);
        f32 inv = 1.0f / len2;
        v[0] *= inv;
        v[1] *= inv;
        v[2] *= inv;
    }
}

// d and a copy of s are normalized; x = s x d, n = d x x; x, n, d are the
// columns of the basis.
#pragma always_inline on
static inline void buildBasis(M4* out, f32* d, const f32* s, const f32* t) {
    f32 up[3];
    f32 x[3];
    f32 n[3];
    normalize3(d);
    up[0] = s[0];
    up[1] = s[1];
    up[2] = s[2];
    normalize3(up);
    fn_800AD72C(x, up, d);
    normalize3(x);
    fn_800AD72C(n, d, x);

    out->m[0] = x[0];
    out->m[1] = n[0];
    out->m[2] = d[0];
    out->m[3] = 0.0f;
    out->m[4] = x[1];
    out->m[5] = n[1];
    out->m[6] = d[1];
    out->m[7] = 0.0f;
    out->m[8] = x[2];
    out->m[9] = n[2];
    out->m[10] = d[2];
    out->m[11] = 0.0f;

    f32 tx = t[0], ty = t[1], tz = t[2];
    out->m[12] = -(out->m[0] * tx + out->m[4] * ty + out->m[8] * tz);
    out->m[13] = -(out->m[1] * tx + out->m[5] * ty + out->m[9] * tz);
    out->m[14] = -(out->m[2] * tx + out->m[6] * ty + out->m[10] * tz);
    out->m[15] = 1.0f - (out->m[3] * tx + out->m[7] * ty + out->m[11] * tz);
}

extern "C" void fn_800A7B64(M4* out, const f32* p, const f32* q, const f32* s) {
    f32 d[3];
    d[0] = p[0] - q[0];
    d[1] = p[1] - q[1];
    d[2] = p[2] - q[2];
    buildBasis(out, d, s, p);
}

extern "C" void fn_800A7F1C(M4* out, const f32* t, const f32* q, const f32* s) {
    f32 d[3];
    d[0] = -q[0];
    d[1] = -q[1];
    d[2] = -q[2];
    buildBasis(out, d, s, t);
}
#pragma always_inline off
