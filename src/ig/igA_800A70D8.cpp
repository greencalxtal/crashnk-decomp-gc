// Engine unit .text 0x800A70D8..0x800A7B64: 4x4 matrix helpers (scale, axis-angle
// rotation, Euler rotation, quaternion to matrix), the projection builders
// fn_800A786C/fn_800A791C and the off-axis perspective fn_800A7A00
// (14 functions). Reconstructed from the retail disassembly; every call's
// arguments were traced in the asm. Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

typedef igF32 f32;
typedef igF64 f64;
typedef igS32 s32;
typedef igU32 u32;
typedef igU8 u8;

extern "C" {
extern f32 lbl_80239B10[];
extern f32 lbl_80239BC8[];
extern void fn_800A67F4(void* a, void* b, void* m);
extern void fn_800A68D8(void* a, void* m);
// MSL: mwcc passes a float argument to these double parameters unconverted
// (retail does the same in this unit).
extern f64 sin(f32 x);
extern f64 cos(f32 x);
extern f64 tan(f32 x);
extern f64 atan(f32 x);
}

// A 4x4 matrix of floats, row-major, indexed by element.
struct M4 {
    f32 m[16];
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

// Axis-angle rotation into the 3x3 part of a 4x4 (fn_800A730C).
static inline void rotAxisAngle(M4* out, const f32* axis, f32 angle) {
    f32 x = axis[0], y = axis[1], z = axis[2];
    f32 s, c, t;
    if (fabsf_(angle) < 9.9e-07f) {
        out->m[10] = 1.0f;
        out->m[5] = 1.0f;
        out->m[0] = 1.0f;
        out->m[9] = 0.0f;
        out->m[8] = 0.0f;
        out->m[6] = 0.0f;
        out->m[4] = 0.0f;
        out->m[2] = 0.0f;
        out->m[1] = 0.0f;
        return;
    }
    s = (f32)sin(angle);
    c = (f32)cos(angle);
    t = 1.0f - c;
    out->m[0] = t * x * x + c;
    out->m[1] = t * x * y + s * z;
    out->m[2] = t * x * z - s * y;
    out->m[4] = t * y * x - s * z;
    out->m[5] = t * y * y + c;
    out->m[6] = t * y * z + s * x;
    out->m[8] = t * z * x + s * y;
    out->m[9] = t * z * y - s * x;
    out->m[10] = t * z * z + c;
}

static inline void setLastColumn(M4* out) {
    out->m[12] = lbl_80239BC8[0];
    out->m[13] = lbl_80239BC8[1];
    out->m[14] = lbl_80239BC8[2];
    out->m[15] = lbl_80239BC8[3];
    out->m[3] = lbl_80239B10[0];
    out->m[7] = lbl_80239B10[1];
    out->m[11] = lbl_80239B10[2];
}

extern "C" void fn_800A70D8(f32* out, const f32* s) {
    out[0] = s[0];
    out[5] = s[1];
    out[10] = s[2];
}

extern "C" void fn_800A70F4(f32* m, const f32* s) {
    f32 x = s[0], y = s[1], z = s[2];
    s32 i;
    for (i = 0; i < 4; i++) {
        m[i] *= x;
        m[4 + i] *= y;
        m[8 + i] *= z;
    }
}

extern "C" void fn_800A7194(f32* m, const f32* s) {
    f32 x = s[0], y = s[1], z = s[2];
    m[0] *= x;
    m[1] *= y;
    m[2] *= z;
    m[4] *= x;
    m[5] *= y;
    m[6] *= z;
    m[8] *= x;
    m[9] *= y;
    m[10] *= z;
    m[12] *= x;
    m[13] *= y;
    m[14] *= z;
}

extern "C" void fn_800A730C(M4* out, const f32* axis, f32 angle);

extern "C" void fn_800A7234(M4* out, const f32* axis, f32 angle) {
    fn_800A730C(out, axis, angle);
    setLastColumn(out);
}

extern "C" void fn_800A730C(M4* out, const f32* axis, f32 angle) {
    rotAxisAngle(out, axis, angle);
}

extern "C" void fn_800A7450(M4* out, f32 ax, f32 ay, f32 az) {
    f32 s0, c0, s1, c1, s2, c2;
    f32 a, b;
    if (ax != 0.0f) {
        s0 = (f32)sin(ax);
        c0 = (f32)cos(ax);
    } else {
        s0 = 0.0f;
        c0 = 1.0f;
    }
    if (ay != 0.0f) {
        s1 = (f32)sin(ay);
        a = s0 * s1;
        c1 = (f32)cos(ay);
    } else {
        s1 = 0.0f;
        a = 0.0f;
        c1 = 1.0f;
    }
    if (az != 0.0f) {
        s2 = (f32)sin(az);
        b = c0 * s2;
        c2 = (f32)cos(az);
    } else {
        s2 = 0.0f;
        b = 0.0f;
        c2 = 1.0f;
    }
    out->m[0] = c1 * c2;
    out->m[1] = c1 * s2;
    out->m[2] = -s1;
    out->m[4] = a * c2 - b;
    out->m[5] = a * s2 + c0 * c2;
    out->m[6] = s0 * c1;
    out->m[8] = (c0 * c2) * s1 + s0 * s2;
    out->m[9] = b * s1 - s0 * c2;
    out->m[10] = c0 * c1;
}

extern "C" void fn_800A72A0(M4* out, f32 x, f32 y, f32 z) {
    fn_800A7450(out, x, y, z);
    setLastColumn(out);
}

#pragma dont_inline on
extern "C" void fn_800A7610(void* arg0, const f32* axis, f32 angle) {
    M4 m;
    fn_800A7234(&m, axis, angle);
    fn_800A68D8(arg0, &m);
}

extern "C" void fn_800A764C(void* arg0, const f32* axis, f32 angle) {
    M4 m;
    fn_800A7234(&m, axis, angle);
    fn_800A67F4(arg0, arg0, &m);
}

#pragma dont_inline off
extern "C" void fn_800A76F8(M4* out, const f32* q);

extern "C" void fn_800A768C(M4* out, const f32* q) {
    fn_800A76F8(out, q);
    setLastColumn(out);
}

// sqrt through frsqrte and three Newton steps, as retail inlines it.
static inline f32 sqrtApprox(f32 x) {
    f64 e = __frsqrte(x);
    e = 0.5 * e * -(x * (e * e) - 3.0);
    e = 0.5 * e * -(x * (e * e) - 3.0);
    e = 0.5 * e * -(x * (e * e) - 3.0);
    return (f32)(x * e);
}

extern "C" void fn_800A76F8(M4* out, const f32* q) {
    f32 x = q[0], y = q[1], z = q[2], w = q[3];
    f32 n = w * w + (z * z + (x * x + y * y));
    f32 inv, xx, yy, zz, xy, xz, yz, xw, yw, zw;
    if (n > 0.0f) n = sqrtApprox(n);
    inv = 1.0f / n;
    x *= inv;
    y *= inv;
    z *= inv;
    w *= inv;
    xx = x * x;
    yy = y * y;
    zz = z * z;
    xy = x * y;
    xz = x * z;
    yz = y * z;
    xw = x * w;
    yw = y * w;
    zw = z * w;
    out->m[0] = 1.0f - 2.0f * (yy + zz);
    out->m[1] = 2.0f * (xy - zw);
    out->m[2] = 2.0f * (xz + yw);
    out->m[4] = 2.0f * (xy + zw);
    out->m[5] = 1.0f - 2.0f * (zz + xx);
    out->m[6] = 2.0f * (yz - xw);
    out->m[8] = 2.0f * (xz - yw);
    out->m[9] = 2.0f * (yz + xw);
    out->m[10] = 1.0f - 2.0f * (yy + xx);
}

extern "C" void fn_800A786C(M4* out, f32 n0, f32 n1, f32 n2, f32 n3, f32 n4, f32 n5) {
    f32 a = 1.0f / (n1 - n0);
    f32 b = 1.0f / (n3 - n2);
    f32 c = 1.0f / (n5 - n4);
    out->m[0] = 2.0f * a;
    out->m[4] = 0.0f;
    out->m[8] = 0.0f;
    out->m[12] = a * -(n1 + n0);
    out->m[1] = 0.0f;
    out->m[5] = 2.0f * b;
    out->m[9] = 0.0f;
    out->m[13] = b * -(n3 + n2);
    out->m[2] = 0.0f;
    out->m[6] = 0.0f;
    out->m[10] = -2.0f * c;
    out->m[14] = c * -(n5 + n4);
    out->m[3] = 0.0f;
    out->m[7] = 0.0f;
    out->m[11] = 0.0f;
    out->m[15] = 1.0f;
}

extern "C" void fn_800A791C(M4* out, f32 n0, f32 n1, f32 n2, f32 n3, f32 n4, f32 n5) {
    f32 a = 1.0f / (n1 - n0);
    f32 b = 1.0f / (n3 - n2);
    f32 c = 1.0f / (n5 - n4);
    f32 t = 2.0f * n4;
    out->m[0] = t * a;
    out->m[4] = 0.0f;
    out->m[8] = a * (n1 + n0);
    out->m[12] = 0.0f;
    out->m[1] = 0.0f;
    out->m[5] = t * b;
    out->m[9] = b * (n3 + n2);
    out->m[13] = 0.0f;
    out->m[2] = 0.0f;
    out->m[6] = 0.0f;
    out->m[10] = c * -(n5 + n4);
    out->m[14] = c * (-2.0f * n5 * n4);
    out->m[3] = 0.0f;
    out->m[7] = 0.0f;
    out->m[11] = -1.0f;
    out->m[15] = 0.0f;
}

extern "C" void fn_800A7A00(M4* out, f32 f0, f32 f1, f32 f2, f32 f3, f32 f4) {
    f32 a, b, t0, t1, t2;
    if (f0 < 0.0f) {
        a = f1;
        b = 2.0f * (f32)atan(f2 * (f3 * (f32)tan(0.5f * f1)) / f3);
    } else {
        b = f0;
        a = 2.0f * (f32)atan(f3 * (f32)tan(0.5f * f0) / f2 / f3);
    }
    t0 = -(f32)tan(0.5f * b);
    t1 = f3 * t0;
    t2 = f3 * -(f32)tan(0.5f * a);
    fn_800A791C(out, t1, -t1, t2, -t2, f3, f4);
}
