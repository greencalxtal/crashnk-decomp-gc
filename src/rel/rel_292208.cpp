// REL unit .text 0x292208..0x292918 (Havok physics: rigid body integration).
//
// fn_1_292208(self, dt) integrates one step: position (+0x30) by the linear
// velocity (+0x60), orientation quaternion (+0x40 w, +0x50..0x58 xyz) by the
// angular velocity (+0x70) through fn_1_5B004 and renormalises it, then adds
// the accumulated force (+0x80, scaled by +0xA4) to the velocity and the
// torque (+0x90, rotated by the 3x3 at +0x120) to the angular velocity, and
// clears both accumulators before fn_1_290890(self).
// fn_1_2925C8(self, t) interpolates the same state from the snapshot at
// +0x150..0x1A0 (t == 0 copies the snapshot), then calls fn_1_290890 and
// fn_1_293394 and stores t at +0x14.
//
// Retail stores an uninitialised f31 to +0x5C in both functions; the port
// stores the old value (unchanged) instead.

#include "fake_tgmath.h"

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
typedef double f64;

struct Body {
    u8 pad00[0x14];
    f32 t;           // 0x14
    s8 fHigh : 1;    // 0x18, mask 0x80
    s8 fMid : 1;     // mask 0x40
    s8 fLow : 1;     // mask 0x20
    s8 fRest : 5;
    u8 pad19[0x30 - 0x19];
    f32 pos[4];      // 0x30
    f32 w;           // 0x40
    u8 pad44[0x50 - 0x44];
    f32 xyz[4];      // 0x50
    f32 vel[4];      // 0x60
    f32 ang[4];      // 0x70
    f32 force[4];    // 0x80
    f32 torque[4];   // 0x90
    u8 padA0[4];
    f32 mass;        // 0xA4
    u8 padA8[0x120 - 0xA8];
    f32 m[3][4];     // 0x120
    f32 snapPos[4];  // 0x150
    f32 snapW;       // 0x160
    u8 pad164[0x170 - 0x164];
    f32 snapXyz[4];  // 0x170
    f32 snapVel[4];  // 0x180
    f32 snapAng[4];  // 0x190
    f32 snapScale;   // 0x1A0
};
extern "C" {
void fn_1_5B004(void* a, void* b);
void fn_1_290890(Body* self);
void fn_1_293394(Body* self);
}
extern int __float_nan[];

static inline u8* B(void* p, u32 off) { return (u8*)p + off; }
template <typename T> static inline T& A(void* p, u32 off) { return *(T*)B(p, off); }

// Retail reads an uninitialised f31 here; other targets get 0.
#ifdef __MWERKS__
#define UNINIT_F32(n) f32 n
#else
#define UNINIT_F32(n) f32 n = 0.0f
#endif

struct V4 {
    f32 x, y, z, w;
} __attribute__((aligned(16)));

struct Q8 {
    f32 w;
    f32 pad[3];
    f32 v[4];
};

// MSL __fpclassifyf, inlined.
static inline int fpclassify_f(f32 x) {
    switch ((*(s32*)&x) & 0x7F800000) {
    case 0x7F800000: {
        if ((*(s32*)&x) & 0x007FFFFF)
            return 1;
        else
            return 2;
        break;
    }
    case 0: {
        if ((*(s32*)&x) & 0x007FFFFF)
            return 5;
        else
            return 3;
        break;
    }
    }
    return 4;
}

static inline f32 len_sqrt(f32 x) {
    if (x > 0.0f) {
        f64 g = __frsqrte(x);
        g = 0.5 * g * -(((f64)x * (g * g)) - 3.0);
        g = 0.5 * g * -(((f64)x * (g * g)) - 3.0);
        g = 0.5 * g * -(((f64)x * (g * g)) - 3.0);
        return (f32)((f64)x * g);
    } else if (x < 0.0) {
        return *(f32*)__float_nan;
    } else if (fpclassify_f(x) == 1) {
        return *(f32*)__float_nan;
    }
    return x;
}

extern "C" void fn_1_292208(Body* self, f32 dt) {
    UNINIT_F32(u);
    f32 d0 = dt * self->vel[0];
    f32 d1 = dt * self->vel[1];
    f32 d2 = dt * self->vel[2];
    self->pos[0] = self->pos[0] + d0;
    self->pos[1] = self->pos[1] + d1;
    self->pos[2] = self->pos[2] + d2;
    Q8 a __attribute__((aligned(16)));
    a.w = 0.0f;
    a.v[0] = self->ang[0];
    a.v[1] = self->ang[1];
    a.v[2] = self->ang[2];
    a.v[3] = self->ang[3];
    fn_1_5B004(&a, &self->w);
    volatile V4 old;
    f32 o0 = self->xyz[0], o1 = self->xyz[1], o2 = self->xyz[2], o3 = self->xyz[3];
    old.x = o0;
    old.y = o1;
    old.z = o2;
    old.w = o3;
    f32 h0 = dt * (0.5f * a.v[0]);
    f32 h1 = dt * (0.5f * a.v[1]);
    f32 h2 = dt * (0.5f * a.v[2]);
    self->xyz[0] = o0 + h0;
    self->xyz[1] = o1 + h1;
    self->xyz[2] = o2 + h2;
    self->xyz[3] = u;
    self->w = dt * (0.5f * a.w) + self->w;
    f32 x = self->xyz[0], y = self->xyz[1], z = self->xyz[2];
    f32 w = self->w;
    f32 xx = x * x, yy = y * y, zz = z * z, ww = w * w;
    f32 len = len_sqrt(ww + (zz + (xx + yy)));
    self->w = self->w / len;
    f32 inv = 1.0f / len;
    self->xyz[0] *= inv;
    self->xyz[1] *= inv;
    self->xyz[2] *= inv;
    volatile V4 fv;
    f32 f0 = dt * self->force[0];
    f32 f1 = dt * self->force[1];
    f32 f2 = dt * self->force[2];
    fv.x = f0;
    fv.y = f1;
    fv.z = f2;
    f32 m = self->mass;
    self->vel[0] += m * f0;
    self->vel[1] += m * f1;
    self->vel[2] += m * f2;
    f32 t0 = self->torque[0], t1 = self->torque[1], t2 = self->torque[2];
    volatile V4 rv;
    f32 r[3];
    r[0] = self->m[2][0] * t2 + (self->m[0][0] * t0 + self->m[1][0] * t1);
    r[1] = self->m[2][1] * t2 + (self->m[0][1] * t0 + self->m[1][1] * t1);
    r[2] = self->m[2][2] * t2 + (self->m[0][2] * t0 + self->m[1][2] * t1);
    rv.x = r[0];
    rv.y = r[1];
    rv.z = r[2];
    rv.w = u;
    self->ang[0] += dt * r[0];
    self->ang[1] += dt * r[1];
    self->ang[2] += dt * r[2];
    self->force[0] = 0.0f;
    self->force[1] = 0.0f;
    self->force[2] = 0.0f;
    self->torque[0] = 0.0f;
    self->torque[1] = 0.0f;
    self->torque[2] = 0.0f;
    fn_1_290890(self);
}

extern "C" void fn_1_2925C8(Body* self, f32 t) {
    if ((self->fLow | self->fHigh) == 0 && t != self->t) {
        if (t == 0.0f) {
            self->pos[0] = self->snapPos[0];
            self->pos[1] = self->snapPos[1];
            self->pos[2] = self->snapPos[2];
            self->pos[3] = self->snapPos[3];
            self->w = self->snapW;
            self->xyz[0] = self->snapXyz[0];
            self->xyz[1] = self->snapXyz[1];
            self->xyz[2] = self->snapXyz[2];
            self->xyz[3] = self->snapXyz[3];
        } else {
            UNINIT_F32(u);
            UNINIT_F32(v);
            f32 s = t * self->snapScale;
            f32 p1 = self->snapPos[1];
            f32 p2 = self->snapPos[2];
            f32 d0 = s * self->snapVel[0];
            f32 d1 = s * self->snapVel[1];
            f32 d2 = s * self->snapVel[2];
            self->pos[0] = self->snapPos[0] + d0;
            self->pos[1] = p1 + d1;
            self->pos[2] = p2 + d2;
            self->pos[3] = v;
            Q8 a __attribute__((aligned(16)));
            a.w = 0.0f;
            a.v[0] = self->snapAng[0];
            a.v[1] = self->snapAng[1];
            a.v[2] = self->snapAng[2];
            a.v[3] = self->snapAng[3];
            fn_1_5B004(&a, &self->snapW);
            volatile V4 old;
            f32 o0 = self->snapXyz[0], o1 = self->snapXyz[1], o2 = self->snapXyz[2];
            f32 o3 = self->snapXyz[3];
            old.x = o0;
            old.y = o1;
            old.z = o2;
            old.w = o3;
            f32 h0 = s * (0.5f * a.v[0]);
            f32 h1 = s * (0.5f * a.v[1]);
            f32 h2 = s * (0.5f * a.v[2]);
            self->xyz[0] = o0 + h0;
            self->xyz[1] = o1 + h1;
            self->xyz[2] = o2 + h2;
            self->xyz[3] = u;
            self->w = s * (0.5f * a.w) + self->snapW;
            f32 x = self->xyz[0], y = self->xyz[1], z = self->xyz[2];
            f32 w = self->w;
            f32 xx = x * x, yy = y * y, zz = z * z, ww = w * w;
            f32 len = len_sqrt(ww + (zz + (xx + yy)));
            self->w = self->w / len;
            f32 inv = 1.0f / len;
            self->xyz[0] *= inv;
            self->xyz[1] *= inv;
            self->xyz[2] *= inv;
        }
        fn_1_290890(self);
        fn_1_293394(self);
        self->t = t;
    }
}
