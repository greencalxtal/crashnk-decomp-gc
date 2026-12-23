// main_rel unit .text 0x8F994-0x90774: kart physics states (timed stun/
// spin-out, scripted pull, drift boost release) and the trick-jump exit.
//
// The kart is accessed by raw offset: only offsets, constants and call
// targets are verified from retail. kart+0x2C points at a holder whose first
// word is the physics body; body+0x94 is its parameter block (+0x30 position).

#include "fake_tgmath.h"

typedef float f32;
typedef unsigned char u8;

#define F(p, o) (*(f32*)((char*)(p) + (o)))
#define I(p, o) (*(int*)((char*)(p) + (o)))
#define B(p, o) (*(u8*)((char*)(p) + (o)))
#define PT(p, o) (*(void**)((char*)(p) + (o)))

// Retail copies this one word by word (POD) and Vec4 float by float.
struct Vec3 {
    f32 x, y, z;
};

struct Vec4 {
    f32 x, y, z, w;
    Vec4() {}
    Vec4(const Vec4& o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
} __attribute__((aligned(16)));

extern "C" {
double fn_80082188(double x); // acos wrapper
void fn_1_37C78(void* obj, void* v);
void fn_1_8B78C(void* obj, void* v);
void fn_1_8BB00(void* k);
void fn_1_8C9C8(void* k, int state, int arg);
void fn_1_90DB8(void* k, u8 flag, f32 rate, f32 target, f32 coupling);
void fn_1_90EDC(void* k, f32* v, f32 dt);
void fn_1_911D0(void* k, f32* p, u8 mode, f32 time);
void fn_1_91384(void* k);
void fn_1_91978(void* k);
void fn_1_92038(void* k, int idx, f32 t);
void fn_1_9339C(void* k, f32* p, f32 dt);
f32 fn_1_942A4(void* k);
void fn_1_231B3C(void* mgr, void* obj);

extern u8* lbl_1_bss_60E68;
extern Vec4 lbl_1_bss_68C50; // zero vector
}

static inline void* bodyOf(void* kart) {
    return *(void**)PT(kart, 0x2C);
}

static inline f32 absf(f32 x) {
    return x < 0.0f ? -x : x;
}

// v clamped to [-lim, lim] the way retail does it (min first, then max).
static inline f32 clampTo(f32 v, f32 lim) {
    f32 m = v < lim ? v : lim;
    f32 nl = -lim;
    if (m > nl) return v < lim ? v : lim;
    return nl;
}

static inline void drive(void* k, Vec3 dir, f32 dt) {
    fn_1_90EDC(k, &dir.x, dt);
}

static inline Vec3 makeVec3(f32 x, f32 y, f32 z) {
    Vec3 v;
    v.x = x;
    v.y = y;
    v.z = z;
    return v;
}

static inline void stopBody(void* k) {
    Vec4 v = lbl_1_bss_68C50;
    fn_1_8B78C(bodyOf(k), &v);
}

static inline void stopSpin(void* k) {
    Vec4 v = lbl_1_bss_68C50;
    fn_1_37C78(bodyOf(k), &v);
}

// Bleeds off +0x4B8, replacing the body's velocity along its +0x20 axis by it.
extern "C" void fn_1_8F994(void* k, f32 dt) {
    fn_1_91384(k);
    fn_1_91978(k);
    f32 v = F(k, 0x4B8);
    f32 a = absf(v);
    f32 t = (1.0f / F(k, 0x4B4)) * a;
    t = 1.0f - t;
    f32 lim = ((1.0f - t * (t * t)) * (F(k, 0x1B4) - F(k, 0x1B0)) + F(k, 0x1B0)) * dt;
    v = clampTo(v, lim);
    F(k, 0x4B8) = F(k, 0x4B8) - v;
    f32 amount = v / dt;
    void* obj = bodyOf(k);
    Vec4 vel;
    vel.x = F(obj, 0x70);
    vel.y = F(obj, 0x74);
    vel.z = F(obj, 0x78);
    vel.w = F(obj, 0x7C);
    Vec4 axis = *(Vec4*)((char*)obj + 0x20);
    f32 d = vel.z * axis.z + (vel.x * axis.x + vel.y * axis.y);
    Vec4 along = axis;
    along.x *= d;
    along.y *= d;
    along.z *= d;
    vel.x -= along.x;
    vel.y -= along.y;
    vel.z -= along.z;
    Vec4 add = axis;
    add.x *= amount;
    add.y *= amount;
    add.z *= amount;
    vel.x += add.x;
    vel.y += add.y;
    vel.z += add.z;
    fn_1_8B78C(obj, &vel);
    Vec3 dir = *(Vec3*)((char*)k + 0x1C0);
    fn_1_90EDC(k, &dir.x, dt);
    if (absf(F(k, 0x4B8)) <= 0.01f) fn_1_8C9C8(k, 2, 0);
}

// Same for +0x4E8, adding the push on top of the velocity.
extern "C" void fn_1_8FBBC(void* k, f32 dt) {
    f32 v = F(k, 0x4E8);
    f32 a = absf(v);
    f32 t = (2.0f / F(k, 0x2EC)) * a;
    t -= 1.0f;
    f32 c = t * (t * t);
    c += 1.0f;
    f32 lim = (c * 0.5f * (F(k, 0x2F0) - F(k, 0x2F4)) + F(k, 0x2F4)) * dt;
    v = clampTo(v, lim);
    F(k, 0x4E8) = F(k, 0x4E8) - v;
    if (absf(F(k, 0x4E8)) <= 0.01f) fn_1_8C9C8(k, 2, 0);
    f32 amount = v / dt;
    void* obj = bodyOf(k);
    Vec4 push = *(Vec4*)((char*)obj + 0x20);
    push.x *= amount;
    push.y *= amount;
    push.z *= amount;
    push.x += F(obj, 0x70);
    push.y += F(obj, 0x74);
    push.z += F(obj, 0x78);
    fn_1_8B78C(obj, &push);
    fn_1_91384(k);
    fn_1_91978(k);
    void* p = PT(k, 0x424);
    Vec3 s = *(Vec3*)((char*)k + 0x2F8);
    s.x *= F(p, 0x18);
    s.z *= F(p, 0x18);
    s.y *= F(p, 0x1C);
    Vec3 dir = s;
    fn_1_90EDC(k, &dir.x, dt);
}

// Timed state at +0x500: holds the body, then removes the kart object.
extern "C" void fn_1_8FDEC(void* k, f32 dt) {
    stopBody(k);
    if (B(k, 0x505) != 0) {
        stopSpin(k);
    } else if (F(k, 0x500) > F(k, 0x308)) {
        f32 saved = F(k, 0x460);
        F(k, 0x460) = F(k, 0x30C);
        fn_1_91384(k);
        F(k, 0x460) = saved;
    }
    F(k, 0x500) += dt;
    if (F(k, 0x500) > F(k, 0x304)) {
        fn_1_231B3C(lbl_1_bss_60E68, bodyOf(k));
        fn_1_8BB00(k);
    }
}

extern "C" void fn_1_8FF30(void* k, f32 dt) {
    F(k, 0x520) -= dt;
    if (F(k, 0x520) <= 0.0f) fn_1_8C9C8(k, 2, 0);
    fn_1_91384(k);
    f32 side = F(k, 0x524);
    drive(k, makeVec3(side, side, 0.0f), dt);
}

extern "C" void fn_1_8FFE4(void* k, f32 dt) {
    stopBody(k);
    stopSpin(k);
    F(k, 0x52C) -= dt;
    if (F(k, 0x52C) < 0.0f) {
        fn_1_231B3C(lbl_1_bss_60E68, bodyOf(k));
        fn_1_8BB00(k);
    }
}

typedef void (*TargetFn)(void* ctx, Vec4* out);

// Held still until +0x534, then pulled toward the point given by the callback
// at +0x53C (speed capped at +0x544) until +0x538.
extern "C" void fn_1_900E4(void* k, f32 dt) {
    F(k, 0x530) += dt;
    if (F(k, 0x530) >= F(k, 0x538)) fn_1_8C9C8(k, 2, 0);
    if (F(k, 0x530) < F(k, 0x534)) {
        stopBody(k);
        stopSpin(k);
        return;
    }
    TargetFn fn = (TargetFn)PT(k, 0x53C);
    if (fn == 0) {
        fn_1_8C9C8(k, 2, 0);
        return;
    }
    Vec4 target;
    fn(PT(k, 0x540), &target);
    Vec4 d = target;
    void* params = PT(bodyOf(k), 0x94);
    Vec4 pos = *(Vec4*)((char*)params + 0x30);
    d.x -= pos.x;
    d.y -= pos.y;
    d.z -= pos.z;
    f32 len = sqrtf(d.z * d.z + (d.x * d.x + d.y * d.y));
    f32 max = F(k, 0x544) * dt;
    if (len > max) {
        f32 s = max / len;
        d.x *= s;
        d.y *= s;
        d.z *= s;
    }
    f32 inv = 1.0f / dt;
    d.x *= inv;
    d.y *= inv;
    d.z *= inv;
    fn_1_37C78(bodyOf(k), &d);
}

extern "C" void fn_1_90368(void* k, f32 dt) {
    fn_1_9339C(k, (f32*)((char*)k + 0x29C), dt);
    F(k, 0x548) -= dt;
    if (F(k, 0x548) < 0.0f) {
        f32 t = 2.0f * (fn_1_942A4(k) - 0.5f);
        if (t > 0.0f) {
            fn_1_92038(k, 8, F(k, 0x2BC) + (t * (F(k, 0x2B4) * t) + F(k, 0x2B8) * t));
        }
        fn_1_8C9C8(k, 2, 0);
    }
    void* obj = bodyOf(k);
    Vec4 v = *(Vec4*)((char*)obj + 0x20);
    f32 s = -F(k, 0x384);
    v.x *= s;
    v.y *= s;
    v.z *= s;
    fn_1_37C78(obj, &v);
    stopBody(k);
}

// Releases the charge at +0x490 as a boost of level 0..2 from +0x498.
extern "C" int fn_1_904CC(void* k) {
    if (F(k, 0x490) > 0.0f) {
        f32 c = F(k, 0x498);
        if (c >= F(k, 0x12C)) {
            fn_1_92038(k, 2, 1.0f);
        } else if (c >= F(k, 0x130)) {
            fn_1_92038(k, 1, 1.0f);
        } else if (c >= F(k, 0x134)) {
            fn_1_92038(k, 0, 1.0f);
        }
    }
    F(k, 0x490) = 0.0f;
    B(k, 0x495) = 0;
    return 1;
}

// Sets the spin target from the angle between the body's +0x10 and +0x50
// axes, scaled by the steering value at +0x4A8.
extern "C" int fn_1_90590(void* k) {
    if (B(k, 0x450) == 0 && I(k, 0x3E0) != 7) {
        void* obj = bodyOf(k);
        f32 a = (f32)fn_80082188(F(obj, 0x18) * F(obj, 0x58) +
                                     (F(obj, 0x10) * F(obj, 0x50) + F(obj, 0x14) * F(obj, 0x54)));
        obj = bodyOf(k);
        f32 angle = a;
        if (F(obj, 0x38) * F(obj, 0x58) +
                (F(obj, 0x30) * F(obj, 0x50) + F(obj, 0x34) * F(obj, 0x54)) > 0.0f) {
            angle = -a;
        }
        f32 s = F(k, 0x4A8);
        f32 coupling, scale;
        if (s > 0.0f) {
            scale = s * (F(k, 0x160) - F(k, 0x15C)) + F(k, 0x15C);
            coupling = s * (F(k, 0x16C) - F(k, 0x168)) + F(k, 0x168);
        } else {
            s = -s;
            scale = s * (F(k, 0x158) - F(k, 0x15C)) + F(k, 0x15C);
            coupling = s * (F(k, 0x164) - F(k, 0x168)) + F(k, 0x168);
        }
        angle *= scale;
        fn_1_90DB8(k, 1, F(k, 0x154), angle, coupling);
        f32 zero[3];
        zero[0] = 0.0f;
        zero[1] = 0.0f;
        zero[2] = 0.0f;
        fn_1_911D0(k, zero, 0, absf(angle) / F(k, 0x154));
    }
    return 1;
}

extern "C" int fn_1_90714(void* k) {
    return F(k, 0x500) > F(k, 0x304);
}

extern "C" int fn_1_9072C(void* k, int msg) {
    if (msg != 1) return 0;
    fn_1_231B3C(lbl_1_bss_60E68, bodyOf(k));
    return 1;
}
