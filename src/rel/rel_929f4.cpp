// REL unit .text 0x929F4..0x941F4: kart physics helpers (bounce/collision
// impulses, hop timers, event handler for surface contact events).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
//
// The kart and the event record are accessed by raw offset: only offsets,
// constants and call targets are verified from retail. The kart's +0x2C slot
// points at a holder whose first word is the physics body ("obj"); obj+0x94
// is its parameter block.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#include "fake_tgmath.h"

typedef float f32;
typedef unsigned char u8;

#define F(p, o) (*(f32*)((char*)(p) + (o)))
#define I(p, o) (*(int*)((char*)(p) + (o)))
#define B(p, o) (*(u8*)((char*)(p) + (o)))
#define PT(p, o) (*(void**)((char*)(p) + (o)))

extern "C" {
double fn_80082188(double); // acos wrapper
void fn_1_2E9D8(void* obj, f32* v);
void fn_1_8B78C(void* obj, f32* v);
void fn_1_8C9C8(void* kart, int state, int arg);
void fn_1_91FA8(void* kart, int arg);
u8 fn_1_13AD88(void* p, f32* v);
u8 fn_1_13AF40(void* p, void** out, f32* v);
u8 fn_1_C15BC(void* p, int id);
void fn_1_C1604(void* p, int id, int v);
void fn_1_28ACCC(f32* out, void* src, int idx);
void fn_1_37C78(void* obj, f32* v);
u8 fn_1_56EDC(void* p);
void fn_1_57110(void* p);

extern void* lbl_1_bss_27C0;
extern void* lbl_1_bss_28B0;
extern void* lbl_1_bss_B130;
extern void* lbl_1_bss_1ED2C;
extern f32 lbl_1_bss_68C50[4];
extern u8 lbl_1_rodata_180[];
}

static inline void* bodyOf(void* kart) {
    return *(void**)PT(kart, 0x2C);
}

static inline f32 minf(f32 a, f32 b) {
    return a < b ? a : b;
}
static inline f32 maxf(f32 a, f32 b) {
    return a > b ? a : b;
}

static inline f32 len3(const f32* v) {
    return sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
}

static inline void normalize3(f32* v) {
    f32 len = len3(v);
    if (len != 0.0f) {
        f32 inv = 1.0f / len;
        v[0] *= inv;
        v[1] *= inv;
        v[2] *= inv;
    }
}

static inline f32 clampAcos(f32 d) {
    d = minf(d, 1.0f);
    if (!(d > -1.0f)) d = -1.0f;
    return (f32)fn_80082188(d);
}

// fn_1_929F4: decay of the bump timer at +0x490; when it runs out and the
// hop flags are set, it pushes the body up by a lift derived from +0x110..0x128.
extern "C" void fn_1_929F4(void* k, f32 dt) {
    if (I(k, 0x3E0) == 4) {
        if (B(k, 0x494) != 0) return;
        if (F(k, 0x490) > 0.0f) return;
        if (F(k, 0x498) > F(k, 0x10C)) return;
    }
    if (F(k, 0x490) > 0.0f) {
        F(k, 0x490) = F(k, 0x490) - dt;
        return;
    }
    if (B(k, 0x3FB) == 0 && B(k, 0x3F9) == 0) return;

    if (B(k, 0x428) != 0) {
        void* obj = bodyOf(k);
        f32 v[4];
        v[0] = F(obj, 0x20);
        v[1] = F(obj, 0x24);
        v[2] = F(obj, 0x28);
        v[3] = F(obj, 0x2C);
        f32 s = F(k, 0x114) * F(PT(obj, 0x94), 0x1B0);
        v[0] *= s;
        v[1] *= s;
        v[2] *= s;
        fn_1_2E9D8(obj, v);
    } else {
        void* obj = bodyOf(k);
        f32 cur = F(obj, 0x48);
        f32 hi = F(k, 0x11C);
        f32 lo = F(k, 0x118);
        f32 m = minf(cur, hi);
        if (!(m > lo)) m = lo;
        f32 lift = (m - lo) * F(k, 0x120) + F(k, 0x110);
        f32 over = lift + cur;
        if (over > F(k, 0x124)) lift -= over - F(k, 0x124);
        if (lift > 0.0f) {
            f32 v[3];
            v[0] = 0.0f;
            v[1] = 0.0f;
            v[2] = lift * F(PT(obj, 0x94), 0x1B0);
            fn_1_2E9D8(bodyOf(k), v);
        }
    }
    F(k, 0x490) = F(k, 0x128);
}

// fn_1_92BC4: rotates the body toward direction v: angle about the body's
// axis at +0x10 (angle between v and +0x20), then about +0x30, scaled by
// min(1/a, (1/a)*(a/b)), and submits the combined vector with fn_1_8B78C.
// Retail reads f9 (w of the cross product) uninitialised; unused here.
extern "C" void fn_1_92BC4(void* k, f32* v, f32 a, f32 b) {
    f32 inv = 1.0f / a;
    f32 t = inv * (a / b);
    f32 scale = t < inv ? t : inv;

    void* obj = bodyOf(k);
    f32 c[3];
    // c = axis(+0x10) x v
    c[0] = F(obj, 0x14) * v[2] - F(obj, 0x18) * v[1];
    c[1] = F(obj, 0x18) * v[0] - F(obj, 0x10) * v[2];
    c[2] = F(obj, 0x10) * v[1] - F(obj, 0x14) * v[0];
    if (len3(c) > 0.0f) normalize3(c);

    f32 d = v[1] * F(obj, 0x24) + v[0] * F(obj, 0x20) + v[2] * F(obj, 0x28);
    f32 ang = clampAcos(d);
    f32 dd = v[1] * F(obj, 0x14) + v[0] * F(obj, 0x10) + v[2] * F(obj, 0x18);
    if (dd > 0.0f) ang = -ang;
    f32 k1 = ang * scale;
    f32 r[3];
    r[0] = F(obj, 0x30) * k1;
    r[1] = F(obj, 0x34) * k1;
    r[2] = F(obj, 0x38) * k1;

    obj = bodyOf(k);
    f32 d2 = c[1] * F(obj, 0x34) + c[0] * F(obj, 0x30) + c[2] * F(obj, 0x38);
    f32 ang2 = clampAcos(d2);
    f32 d3 = v[1] * F(obj, 0x34) + v[0] * F(obj, 0x30) + v[2] * F(obj, 0x38);
    if (d3 < 0.0f) ang2 = -ang2;
    f32 k2 = ang2 * scale;
    r[0] += F(obj, 0x10) * k2;
    r[1] += F(obj, 0x14) * k2;
    r[2] += F(obj, 0x18) * k2;

    obj = bodyOf(k);
    r[0] += F(obj, 0x70);
    r[1] += F(obj, 0x74);
    r[2] += F(obj, 0x78);
    fn_1_8B78C(bodyOf(k), r);
}

// fn_1_92FC4: if the surface table says the current surface pushes, add the
// tangential part of v (v minus its component along body +0x20), clamped by
// +0x318 and scaled by +0x314, to the velocity accumulator at +0x3B0.
extern "C" void fn_1_92FC4(void* k, f32* v) {
    u8 pushes;
    if (lbl_1_bss_27C0 != 0) {
        pushes = lbl_1_rodata_180[I(lbl_1_bss_27C0, 0x124)];
    } else {
        pushes = lbl_1_rodata_180[I(lbl_1_bss_28B0, 0x24C)];
    }
    if (pushes == 0) return;

    void* obj = bodyOf(k);
    f32 nx = F(obj, 0x20), ny = F(obj, 0x24), nz = F(obj, 0x28);
    f32 d = v[1] * ny + v[0] * nx + v[2] * nz;
    f32 p[3];
    p[0] = v[0] - nx * d;
    p[1] = v[1] - ny * d;
    p[2] = v[2] - nz * d;
    f32 len = len3(p);
    if (len != 0.0f) {
        f32 inv = 1.0f / len;
        p[0] *= inv;
        p[1] *= inv;
        p[2] *= inv;
    } else {
        len = 0.0f;
    }
    if (len >= F(k, 0x318)) len = F(k, 0x318);
    f32 s = F(k, 0x314) * len;
    p[0] *= s;
    p[1] *= s;
    p[2] *= s;
    F(k, 0x3B0) = F(k, 0x3B0) + p[0];
    F(k, 0x3B4) = F(k, 0x3B4) + p[1];
    F(k, 0x3B8) = F(k, 0x3B8) + p[2];
}

// fn_1_931CC: keeps the kart's contact record at +0x564 up to date for the
// body's position (obj+0x94+0x30) and applies its push to +0x3B0.
extern "C" void fn_1_931CC(void* k) {
    void* g = lbl_1_bss_B130;
    void* par = PT(bodyOf(k), 0x94);
    f32 pos[3];
    pos[0] = F(par, 0x30);
    pos[1] = F(par, 0x34);
    pos[2] = F(par, 0x38);

    if (PT(k, 0x564) != 0) {
        if (fn_1_13AD88(PT(k, 0x564), pos) == 0) {
            PT(k, 0x564) = 0;
            return;
        }
        void* rec = PT(PT(k, 0x564), 0x40);
        if (I(k, 0x3E0) == 4) {
            if (B(rec, 0x3C) == 0) return;
        }
        f32 s = F(rec, 0x2C);
        F(k, 0x3B0) = F(k, 0x3B0) + F(rec, 0x30) * s;
        F(k, 0x3B4) = F(k, 0x3B4) + F(rec, 0x34) * s;
        F(k, 0x3B8) = F(k, 0x3B8) + F(rec, 0x38) * s;
    } else {
        void* out = 0;
        if (fn_1_13AF40(PT(g, 0x34), &out, pos)) {
            PT(k, 0x564) = *(void**)out;
        }
    }
}

// fn_1_93360: reset the three slide timers; arm +0x4DC when the attached
// object's +0x64 is positive.
extern "C" void fn_1_93360(void* k) {
    F(k, 0x4E0) = 0.0f;
    F(k, 0x4E4) = 0.0f;
    F(k, 0x4DC) = 0.0f;
    void* o = PT(k, 0x38);
    if (o != 0 && F(o, 0x64) > 0.0f) {
        F(k, 0x4DC) = 0.01f;
    }
}

// fn_1_9339C: slide timer update. p = parameter block of 6 floats.
extern "C" void fn_1_9339C(void* k, f32* p, f32 dt) {
    if (F(k, 0x4E0) < p[0]) {
        F(k, 0x4DC) = minf(0.01f, F(k, 0x4DC));
        F(k, 0x4E4) = 0.0f;
    }
    if (F(k, 0x4DC) > 0.0f) {
        F(k, 0x4DC) = F(k, 0x4DC) - dt;
        if (B(k, 0x3FE) != 0) {
            F(k, 0x4DC) = maxf(0.01f, F(k, 0x4DC));
        }
        F(k, 0x4E4) = 0.0f;
        F(k, 0x4E0) = F(k, 0x4E0) - dt * p[4];
        F(k, 0x4E0) = maxf(F(k, 0x4E0), 0.0f);
        return;
    }
    if (B(k, 0x3FE) != 0) {
        F(k, 0x4E4) = F(k, 0x4E4) + dt;
        if (F(k, 0x4E4) < p[2]) {
            F(k, 0x4E0) = minf(dt * p[5] + F(k, 0x4E0), 1.0f);
        } else if (F(k, 0x4E4) > p[3]) {
            F(k, 0x4DC) = p[1];
        }
        return;
    }
    if (B(k, 0x400) != 0) {
        F(k, 0x4DC) = p[1];
    }
    F(k, 0x4E4) = 0.0f;
    F(k, 0x4E0) = F(k, 0x4E0) - dt * p[4];
    F(k, 0x4E0) = maxf(F(k, 0x4E0), 0.0f);
}

// fn_1_93518: speed multiplier from a 0..1 factor t: 1 + F(+0xB8) * ramp of
// acos(1-t) between +0xB0 and +0xB4.
extern "C" f32 fn_1_93518(void* k, f32 t) {
    if (B(k, 0x428) != 0 || I(k, 0x3E0) == 4) return 1.0f;
    if (t <= 0.0f) return 1.0f;
    f32 a = (f32)fn_80082188(1.0f - t);
    if (a <= F(k, 0xB0)) return 1.0f;
    if (a >= F(k, 0xB4)) return 1.0f + F(k, 0xB8);
    return F(k, 0xB8) * ((a - F(k, 0xB0)) / (F(k, 0xB4) - F(k, 0xB0))) + 1.0f;
}

struct VtObj {
    void** vt;
};

static inline void callVirt34(void* o) {
    typedef void (*Fn)(void*, int);
    Fn f = (Fn)(*(void***)o)[0x34 / 4];
    f(o, 0);
}

// Reset of the +0x4C8 bounce state shared by the three endings of the 0x1B
// event.
static inline void bounceReset(void* k) {
    F(k, 0x4C8) = -1.0f;
    F(k, 0x4D4) = 2.0f * F(k, 0x274);
    B(k, 0x4D8) = 0;
    if (PT(k, 0x38) != 0) callVirt34(PT(k, 0x38));
    I(k, 0x4D0) = 0;
}

// fn_1_935F4: surface contact event handler (e = event record).
extern "C" void fn_1_935F4(void* k, void* e) {
    f32 nx, ny, nz, nw;
    {
        void* a = PT(PT(e, 0x5C), 0xC);
        int idx = B(e, 0x58) ? I(a, 0x6C) : I(a, 0x68);
        if (idx != -1) {
            f32 tmp[4];
            fn_1_28ACCC(tmp, B(e, 0x58) ? PT(a, 0xC) : PT(a, 0x8), idx);
            nx = tmp[0];
            ny = tmp[1];
            nz = tmp[2];
            nw = tmp[3];
        } else {
            nx = F(e, 0x20);
            ny = F(e, 0x24);
            nz = F(e, 0x28);
            nw = F(e, 0x2C);
        }
    }
    (void)nw;

    int type = I(e, 0);
    if (type == 0x1B && F(k, 0x42C) > 2.0f) {
        void* obj = bodyOf(k);
        void* par = PT(obj, 0x94);
        f32 dx = F(e, 0x10) - F(par, 0x30);
        f32 dy = F(e, 0x14) - F(par, 0x34);
        f32 dz = F(e, 0x18) - F(par, 0x38);
        f32 dot = dy * F(obj, 0x24) + dx * F(obj, 0x20) + dz * F(obj, 0x28);
        if (dot < -F(k, 0x5C)) return;

        if (PT(k, 0x38) != 0) {
            void* h = PT(PT(k, 0x38), 0x88);
            if (fn_1_C15BC(h, 0xD)) {
                fn_1_C1604(PT(PT(k, 0x38), 0x88), 0xD, 0);
            }
        }
        B(k, 0x451) = 1;
        F(k, 0x434) = 0.1f;
        F(k, 0x440) = dx;
        F(k, 0x444) = dy;
        F(k, 0x448) = dz;
        F(k, 0x44C) = F(e, 0x1C);
        normalize3((f32*)((char*)k + 0x440));

        obj = bodyOf(k);
        f32 vn = -(F(obj, 0x14) * ny + F(obj, 0x10) * nx + F(obj, 0x18) * nz);
        F(k, 0x438) = maxf(F(k, 0x438), vn);

        if (I(k, 0x3E0) == 4) {
            f32 v[4];
            f32 s = F(PT(bodyOf(k), 0x94), 0x1B0);
            v[0] = nx * s;
            v[1] = ny * s;
            v[2] = nz * s;
            v[3] = nw;
            fn_1_2E9D8(bodyOf(k), v);
            F(k, 0x490) = 0.0f;
            fn_1_8C9C8(k, 4, 0);
        }

        if (F(k, 0x42C) > F(k, 0x2C4)) {
            obj = bodyOf(k);
            f32 qx = F(obj, 0x40), qy = F(obj, 0x44), qz = F(obj, 0x48);
            f32 ax = F(obj, 0x20), ay = F(obj, 0x24), az = F(obj, 0x28);
            f32 qd = qy * ay + qx * ax + qz * az;
            f32 r[3];
            r[0] = qx - ax * qd;
            r[1] = qy - ay * qd;
            r[2] = qz - az * qd;
            if (len3(r) > 0.0f) normalize3(r);
            f32 rd = -(r[1] * ny + r[0] * nx + r[2] * nz);
            if (rd > F(k, 0x2C0)) {
                B(k, 0x450) = 1;
                bounceReset(k);
                fn_1_8C9C8(k, 2, 0);
                f32 w[4];
                w[0] = lbl_1_bss_68C50[0];
                w[1] = lbl_1_bss_68C50[1];
                w[2] = lbl_1_bss_68C50[2];
                w[3] = lbl_1_bss_68C50[3];
                fn_1_37C78(bodyOf(k), w);
                return;
            }
        }

        if (F(k, 0x42C) > F(k, 0x2CC)) {
            f32 amt = B(k, 0x429) ? F(k, 0x2E0) : F(k, 0x2D0);
            if (amt > 0.0f) {
                obj = bodyOf(k);
                void* p94 = PT(obj, 0x94);
                f32 s = -amt * F(p94, 0x1B0);
                F(p94, 0x80) = F(p94, 0x80) + F(obj, 0x50) * s;
                F(p94, 0x84) = F(p94, 0x84) + F(obj, 0x54) * s;
                F(p94, 0x88) = F(p94, 0x88) + F(obj, 0x58) * s;
            }
        }

        int st = I(k, 0x3E0);
        if (st == 6 || st == 5) {
            obj = bodyOf(k);
            f32 ud = ny * F(obj, 0x24) + nx * F(obj, 0x20) + nz * F(obj, 0x28);
            if (ud >= F(k, 0x2C8)) return;
            bounceReset(k);
            fn_1_8C9C8(k, 2, 0);
        } else {
            bounceReset(k);
        }
        return;
    }

    if (type >= 0x18 && type <= 0x1A) {
        if (B(k, 0x402) == 0) {
            B(k, 0x402) = 1;
            F(k, 0x410) = lbl_1_bss_68C50[0];
            F(k, 0x414) = lbl_1_bss_68C50[1];
            F(k, 0x418) = lbl_1_bss_68C50[2];
            F(k, 0x41C) = lbl_1_bss_68C50[3];
        }
        F(k, 0x410) = F(k, 0x410) + nx;
        F(k, 0x414) = F(k, 0x414) + ny;
        F(k, 0x418) = F(k, 0x418) + nz;
        I(k, 0x420) = type;
        if (B(k, 0x428) == 0) {
            void* obj = bodyOf(k);
            void* par = PT(obj, 0x94);
            f32 dx = F(e, 0x10) - F(par, 0x30);
            f32 dy = F(e, 0x14) - F(par, 0x34);
            f32 dz = F(e, 0x18) - F(par, 0x38);
            f32 dot = dy * F(obj, 0x24) + dx * F(obj, 0x20) + dz * F(obj, 0x28);
            // retail also compares the (zero) flag byte with 1 here
            if (dot < 0.0f) B(k, 0x428) = 1;
        }
    } else if (type >= 1 && type <= 0x18) {
        if (B(k, 0x402) == 0) {
            B(k, 0x402) = 1;
            F(k, 0x410) = lbl_1_bss_68C50[0];
            F(k, 0x414) = lbl_1_bss_68C50[1];
            F(k, 0x418) = lbl_1_bss_68C50[2];
            F(k, 0x41C) = lbl_1_bss_68C50[3];
            I(k, 0x420) = type;
        } else if (I(k, 0x420) >= 0xF && I(k, 0x420) <= 0x15) {
            I(k, 0x420) = type;
        }
        F(k, 0x410) = F(k, 0x410) + nx;
        F(k, 0x414) = F(k, 0x414) + ny;
        F(k, 0x418) = F(k, 0x418) + nz;
        if (B(k, 0x428) != 0) {
            void* obj = bodyOf(k);
            void* par = PT(obj, 0x94);
            f32 dx = F(e, 0x10) - F(par, 0x30);
            f32 dy = F(e, 0x14) - F(par, 0x34);
            f32 dz = F(e, 0x18) - F(par, 0x38);
            f32 dot = dy * F(obj, 0x24) + dx * F(obj, 0x20) + dz * F(obj, 0x28);
            // retail also tests the (non-zero) flag byte again here
            if (dot < 0.0f) B(k, 0x428) = 0;
        }
    } else if (type == 0x1C) {
        if (B(k, 0x504) == 0 && I(k, 0x3E0) != 9) fn_1_91FA8(k, 0);
    } else if (type == 0x1D) {
        if (B(k, 0x504) == 0 && I(k, 0x3E0) != 9) fn_1_91FA8(k, 1);
    }
}

// fn_1_940BC: pairing check between two karts a and b for contact kind
// b+0x24; kinds 6 and 8 mark both sides (+0x454 = 0.1, +0x458 = 1) and
// return 0, everything else returns 1.
extern "C" int fn_1_940BC(void* a, void* unused, void* b) {
    (void)unused;
    int kind = I(b, 0x24);
    if (kind == 6) {
        if (PT(a, 0x38) != 0) {
            B(a, 0x458) = 1;
            F(a, 0x454) = 0.1f;
            F(a, 0x45C) = 0.0f;
            B(b, 0x458) = 1;
            F(b, 0x454) = 0.1f;
            F(b, 0x45C) = 0.0f;
            void* t = PT(lbl_1_bss_1ED2C, 0x28);
            if (B(t, 0xB) != 0) {
                if (fn_1_56EDC(PT(b, 0x38))) fn_1_57110(PT(b, 0x38));
                if (fn_1_56EDC(PT(a, 0x38))) fn_1_57110(PT(a, 0x38));
            }
        }
        return 0;
    }
    if (kind == 8) {
        if (PT(a, 0x3C) != 0) {
            B(a, 0x458) = 1;
            F(a, 0x45C) = 0.0f;
            F(a, 0x454) = 0.1f;
            B(b, 0x458) = 1;
            F(b, 0x454) = 0.1f;
            F(b, 0x45C) = 0.0f;
        }
        return 0;
    }
    return 1;
}
