// REL unit .text 0x91978..0x9297C: kart physics (throttle/steer-driven
// impulses on the physics body, per-kart "boost state" fields 0x4C4..0x4D8,
// 0x550, and the 0x1E4 + 12*i boost parameter table).
//
// EQUIVALENT, not matching: retail frames use the 16-byte-aligned stwux
// prologue (an aligned local vector) that this source does not reproduce.
//
// kart+0x2C -> holder, whose first word is the physics body ("obj");
// obj+0x94 is its parameter block (+0x80..0x88 velocity accumulator,
// +0x1B0 impulse scale). kart+0x38 -> driver (+4 vtable, +0x88 status set).
//
// Float constants (rodata): 14AD0 = 0, 14AD4 = -1, 14AF8 = 1, 14B08 = 0.1,
// 14B0C = 0.5, 14B30 = 0.01 (read for |4A8-style| test), 14B34 = 0.0001.

#include "fake_tgmath.h"

#pragma auto_inline off

typedef float f32;
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;

#define F(p, o) (*(f32*)((char*)(p) + (o)))
#define I(p, o) (*(int*)((char*)(p) + (o)))
#define B(p, o) (*(u8*)((char*)(p) + (o)))
#define PT(p, o) (*(void**)((char*)(p) + (o)))

extern "C" {
double cos(double x);
double sin(double x);
void fn_1_17E3C(f32* out, f32* rot, void* v);
void fn_1_37C78(void* obj, f32* q);
void fn_1_53A74(void* obj, s8 a);
u8 fn_1_56EDC(void* drv);
void fn_1_8C9C8(void* kart, int a, int b);
void fn_1_99DF4(int a, int b, void* c);
void fn_1_99E58(int a, int b, void* c);
u8 fn_1_C15BC(void* set, int bit);
void fn_1_C1604(void* set, int bit, int v);
int fn_1_196CF0(u32 a, int b, int c);
u8 fn_8005A5AC(int obj, int type);
void fn_1_91EB4(void* p);
void fn_1_92038(void* k, int idx, f32 t);
void fn_1_9297C(void* k);

extern int lbl_1_bss_2049C;
extern u8* lbl_1_bss_2C318;
extern int lbl_1_bss_4A0F8;
extern int lbl_1_bss_4A100;
}

static inline void* bodyOf(void* kart) {
    return *(void**)PT(kart, 0x2C);
}

static inline bool drvHas(void* k, int bit) {
    void* d = PT(k, 0x38);
    return d && fn_1_C15BC(PT(d, 0x88), bit);
}

// obj.velocity += dir * s (dir = 3 floats at d)
static inline void addImpulse(void* body, f32* d, f32 s) {
    void* pb = PT(body, 0x94);
    F(pb, 0x80) += d[0] * s;
    F(pb, 0x84) += d[1] * s;
    F(pb, 0x88) += d[2] * s;
}

extern "C" void fn_1_91978(void* k) {
    void* d = PT(k, 0x38);
    if (d && fn_1_C15BC(PT(d, 0x88), 2)) return;
    void* tbl = PT(k, 0x424);
    f32 a = F(k, 0x470) * F(tbl, 0);
    if (a <= 0.0f) return;
    if (F(k, 0x42C) <= a) return;
    f32 x = F(k, 0xE0) * F(tbl, 4);
    f32 y = F(k, 0x474) * F(tbl, 8);
    if (x <= y) x = y;
    if (x > 0.0f) {
        void* body = bodyOf(k);
        f32 dir[4];
        dir[0] = F(body, 0x50);
        dir[1] = F(body, 0x54);
        dir[2] = F(body, 0x58);
        dir[3] = F(body, 0x5C);
        addImpulse(body, dir, -1.0f * x * F(PT(body, 0x94), 0x1B0));
        if (I(k, 0x3E0) == 3) {
            F(k, 0x3F0) = 0.0f;
        } else {
            F(k, 0x3EC) = 0.0f;
        }
    }
}

extern "C" void fn_1_91AD4(void* k, f32 dt) {
    void* body = bodyOf(k);
    f32 n[4];
    f32 plane[4];
    if (B(k, 0x428)) {
        n[0] = F(body, 0x20);
        n[1] = F(body, 0x24);
        n[2] = F(body, 0x28);
        n[3] = F(body, 0x2C);
    } else {
        // n[3] is left uninitialised in retail (reads f0)
        n[0] = 0.0f;
        n[1] = 0.0f;
        n[2] = 1.0f;
    }
    f32 lim = F(k, 0x58);
    f32 dotv = F(body, 0x48) * n[2] + (F(body, 0x40) * n[0] + F(body, 0x44) * n[1]);
    if (dotv > lim) {
        f32 s = (-(dotv - lim) * F(PT(body, 0x94), 0x1B0)) / dt;
        addImpulse(body, n, s);
    } else if (dotv < -lim) {
        f32 s = (-(dotv + lim) * F(PT(body, 0x94), 0x1B0)) / dt;
        addImpulse(body, n, s);
    }
    if (F(k, 0x42C) > F(k, 0x54)) {
        if (B(k, 0x428)) {
            f32 ux = F(body, 0x20), uy = F(body, 0x24), uz = F(body, 0x28);
            f32 vx = F(body, 0x40), vy = F(body, 0x44), vz = F(body, 0x48);
            f32 p = -(vz * uz + (vx * ux + vy * uy));
            plane[0] = ux * p + vx;
            plane[1] = uy * p + vy;
            plane[2] = uz * p + vz;
            plane[3] = F(body, 0x2C);
        } else {
            plane[0] = F(body, 0x40);
            plane[1] = F(body, 0x44);
            plane[2] = 0.0f;
            plane[3] = F(body, 0x4C);
        }
        f32 len = plane[2] * plane[2] + (plane[0] * plane[0] + plane[1] * plane[1]);
        if (len > 0.0f) len = sqrtf(len);
        if (len != 0.0f) {
            f32 inv = 1.0f / len;
            plane[0] *= inv;
            plane[1] *= inv;
            plane[2] *= inv;
        } else {
            len = 0.0f;
        }
        if (len > 0.0001f) {
            f32 s = (-(F(k, 0x42C) - F(k, 0x54)) * F(PT(body, 0x94), 0x1B0)) / dt;
            addImpulse(body, plane, s);
        }
    }
}

extern "C" void fn_1_91E44(void* k) {
    if (B(k, 0x3A4)) {
        fn_1_99DF4(lbl_1_bss_2049C, I(k, 0x3A0), (char*)k + 0x50);
    } else {
        fn_1_99E58(lbl_1_bss_2049C, I(k, 0x3A0), (char*)k + 0x50);
    }
    fn_1_91EB4(k);
}

extern "C" void fn_1_91EB4(void* k) {
    I(k, 0xA8) = 0;
    I(k, 0xAC) = 0;
    u32 h = *(u32*)(lbl_1_bss_2C318 + 4);
    if (h) {
        int v = fn_1_196CF0(h, lbl_1_bss_4A100, 0);
        if (!(v && fn_8005A5AC(v, lbl_1_bss_4A100))) v = 0;
        I(k, 0xA8) = v;
        v = fn_1_196CF0(h, lbl_1_bss_4A0F8, 0);
        if (!(v && fn_8005A5AC(v, lbl_1_bss_4A0F8))) v = 0;
        I(k, 0xAC) = v;
    }
}

extern "C" void fn_1_91F90(void* k, u8 v) {
    if (B(k, 0x428) != v) B(k, 0x428) = v;
}

extern "C" void fn_1_91FA8(void* k, s8 v) {
    if (drvHas(k, 0xD)) fn_1_C1604(PT(PT(k, 0x38), 0x88), 0xD, 0);
    B(k, 0x505) = v;
    fn_1_8C9C8(k, 9, 0);
    if (PT(k, 0x38)) fn_1_53A74(PT(k, 0x38), v);
}

static inline f32 maxf(f32 a, f32 b) { return a > b ? a : b; }
static inline f32 minf(f32 a, f32 b) { return a < b ? a : b; }

extern "C" void fn_1_92038(void* k, int idx, f32 t) {
    if (I(k, 0x3E0) == 7) return;
    if (I(k, 0x3E0) == 3) fn_1_8C9C8(k, 2, 0);
    f32 s = t > 0.1f ? t : 0.1f;
    I(k, 0x4C0) = idx;
    char* e = (char*)k + idx * 0xC;
    if (F(k, 0x4C8) > 0.0f) {
        F(k, 0x4C4) = maxf(F(k, 0x4C4), F(e, 0x1E4));
        F(k, 0x4C8) = F(e, 0x1E8) * s + F(k, 0x4C8);
        F(k, 0x4C8) = minf(F(k, 0x4C8), F(k, 0x1D0));
        F(k, 0x4CC) = F(e, 0x1EC) * s;
    } else {
        F(k, 0x4C4) = F(e, 0x1E4);
        F(k, 0x4C8) = F(e, 0x1E8) * s;
        F(k, 0x4CC) = F(e, 0x1EC) * s;
    }
    if (F(k, 0x4CC) > 0.0f && s > F(k, 0x38C)) {
        F(k, 0x550) = maxf(F(k, 0x550), F(k, 0x4CC));
        F(k, 0x550) = maxf(F(k, 0x550), F(k, 0x388));
    }
    if (idx != 0xB) {
        I(k, 0x4D0) = I(k, 0x4D0) + 1;
        F(k, 0x4D4) = -F(k, 0x4C8);
        void* d = PT(k, 0x38);
        if (d) {
            typedef void (*Fn)(void*, int);
            (*(Fn*)((char*)PT(d, 4) + 0x34))(d, I(k, 0x4D0));
        }
    }
    F(k, 0x4BC) = F(k, 0x1D4);
}

extern "C" void fn_1_921F8(void* k, int idx) {
    char* e = (char*)k + idx * 0xC;
    F(k, 0x4C4) = maxf(F(k, 0x4C4), F(e, 0x1E4));
    F(k, 0x4C8) = maxf(F(k, 0x4C8), F(e, 0x1E8));
    F(k, 0x4CC) = F(e, 0x1EC);
    F(k, 0x550) = maxf(F(k, 0x550), F(k, 0x4CC));
    F(k, 0x4D4) = -F(k, 0x4C8);
}

static inline bool inSpin(void* k) {
    int s = I(k, 0x3E0);
    return s == 6 || s == 5;
}

extern "C" void fn_1_92274(void* k, f32 dt) {
    typedef void (*Fn)(void*, int);
    f32 dir[4];
    f32 rot[8];
    f32 out[4];
    f32 q[4];

    if (F(k, 0x4D4) < F(k, 0x274)) {
        F(k, 0x4D4) = F(k, 0x4D4) + dt;
        if (F(k, 0x4D4) >= F(k, 0x274)) {
            if (I(k, 0x3E0) == 4) {
                F(k, 0x4D4) = F(k, 0x274) - dt;
            } else {
                I(k, 0x4D0) = 0;
                void* d = PT(k, 0x38);
                if (d) (*(Fn*)((char*)PT(d, 4) + 0x34))(d, 0);
            }
        }
    }
    if (drvHas(k, 5) && F(k, 0x3F4) < 0.1f && F(k, 0x3EC) > 0.1f) {
        if (F(k, 0x4C8) > 0.0f) {
            F(k, 0x4C4) = maxf(F(k, 0x4C4), F(k, 0x268));
            F(k, 0x4C8) = maxf(F(k, 0x4C8), F(k, 0x26C));
            F(k, 0x4CC) = F(k, 0x270);
            F(k, 0x550) = maxf(F(k, 0x550), F(k, 0x4CC));
            F(k, 0x4D4) = -F(k, 0x4C8);
        } else {
            fn_1_92038(k, 0xB, 1.0f);
        }
    }
    if (F(k, 0x4C8) <= 0.0f) return;
    F(k, 0x4C8) = F(k, 0x4C8) - dt;
    if (F(k, 0x3F4) > 0.0f) {
        fn_1_9297C(k);
        return;
    }
    if (inSpin(k) && F(k, 0x4BC) > dt) {
        F(k, 0x4BC) = F(k, 0x4BC) - dt;
        f32 a = F(k, 0x4A8);
        f32 r;
        if (a > 0.0f) {
            r = a * (F(k, 0x1E0) - F(k, 0x1DC)) + F(k, 0x1DC);
        } else {
            r = -a * (F(k, 0x1D8) - F(k, 0x1DC)) + F(k, 0x1DC);
        }
        void* body = bodyOf(k);
        if (F(body, 0x38) * F(body, 0x58) + (F(body, 0x30) * F(body, 0x50) + F(body, 0x34) * F(body, 0x54)) > 0.0f) {
            r = r * dt;
        } else {
            r = r * -dt;
        }
        r = r * (F(k, 0x4BC) / F(k, 0x1D4));
        f32 half = 0.5f * r;
        rot[0] = (f32)cos((double)half);
        rot[4] = F(body, 0x20);
        rot[5] = F(body, 0x24);
        rot[6] = F(body, 0x28);
        rot[7] = F(body, 0x2C);
        f32 sn = (f32)sin((double)half);
        rot[4] *= sn;
        rot[5] *= sn;
        rot[6] *= sn;
        fn_1_17E3C(out, rot, (char*)bodyOf(k) + 0x40);
        q[0] = out[0];
        q[1] = out[1];
        q[2] = out[2];
        q[3] = out[3];
        fn_1_37C78(bodyOf(k), q);
    } else {
        F(k, 0x4BC) = 0.0f;
    }
    f32 spd = F(k, 0x4C4);
    if (!drvHas(k, 2)) spd *= F(PT(k, 0x424), 0xC);
    spd *= F(PT(k, 0x424), 0x10);
    void* d = PT(k, 0x38);
    if (d && I(d, 0xA0) > 0) spd *= F(k, 0x328);
    if (d && fn_1_56EDC(d)) spd *= F(k, 0x334);
    if (drvHas(k, 0xB)) spd *= F(k, 0x340);
    if (drvHas(k, 0xE)) spd *= F(k, 0x364);
    if (drvHas(k, 0xC)) spd *= F(k, 0x370);
    if (drvHas(k, 3) && !B(PT(PT(k, 0x38), 0x88), 0x68)) spd *= F(k, 0x31C);
    if (F(k, 0x42C) >= spd) return;

    if (inSpin(k)) {
        void* b = bodyOf(k);
        dir[0] = F(b, 0x50);
        dir[1] = F(b, 0x54);
        dir[2] = F(b, 0x58);
        dir[3] = F(b, 0x5C);
    } else {
        f32 a = F(k, 0x480);
        if (a < 0.0f) a = -a;
        void* b = bodyOf(k);
        if (a > 0.01f && B(k, 0x48C)) {
            dir[0] = F(b, 0x50);
            dir[1] = F(b, 0x54);
            dir[2] = F(b, 0x58);
            dir[3] = F(b, 0x5C);
        } else {
            dir[0] = F(b, 0x10);
            dir[1] = F(b, 0x14);
            dir[2] = F(b, 0x18);
            dir[3] = F(b, 0x1C);
        }
    }
    if (!B(k, 0x428) && (inSpin(k) || !B(k, 0x402))) {
        dir[2] = 0.0f;
        f32 len = dir[2] * dir[2] + (dir[0] * dir[0] + dir[1] * dir[1]);
        if (len > 0.0f) len = sqrtf(len);
        if (len != 0.0f) {
            f32 inv = 1.0f / len;
            dir[0] *= inv;
            dir[1] *= inv;
            dir[2] *= inv;
        }
    }
    f32 acc = (spd - F(k, 0x42C)) / dt;
    acc = minf(acc, F(k, 0x1CC));
    void* body = bodyOf(k);
    addImpulse(body, dir, acc * F(PT(body, 0x94), 0x1B0));
}
