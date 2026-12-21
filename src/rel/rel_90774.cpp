// REL unit .text 0x90774..0x91978: kart physics helpers (steering/pitch
// spin integrators, grip/damping impulses, ramp blend, surface force
// accumulation).
//
// EQUIVALENT, not matching (see the equivalents list in docs/).
//
// The kart is accessed by raw offset: only offsets, constants and call
// targets are verified from retail. kart+0x2C points at a holder whose first
// word is the physics body ("obj"); obj+0x94 is its parameter block, whose
// +0x80..0x88 is the velocity accumulator and +0x1B0 the impulse scale.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#include "fake_tgmath.h"

typedef float f32;
typedef unsigned char u8;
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
void fn_1_8B78C(void* obj, f32* v);
u8 fn_8005A5AC(u32 a, int b);
// Retail passes leftover float registers too; they are not arguments.
void fn_1_197278(u32 a, int b, f32* in, f32* out);
void fn_1_91224(void* k);

extern int lbl_1_bss_4A10C;
extern u8* lbl_1_bss_60E68;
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

// obj velocity accumulator += d (retail goes through a Vec4 temp).
static inline void addVel(void* obj, f32 dx, f32 dy, f32 dz) {
    void* p = PT(obj, 0x94);
    F(p, 0x80) += dx;
    F(p, 0x84) += dy;
    F(p, 0x88) += dz;
}

// Rotate the body about its +0x20 axis by 2*half radians: quaternion
// (cos, axis*sin) applied to obj+0x40 then stored with fn_1_37C78.
static void spinBody(void* k, f32 half) {
    void* obj = bodyOf(k);
    f32 rot[16];
    f32 out[4];
    f32 q[4];
    rot[0] = (f32)cos((double)half);
    rot[4] = F(obj, 0x20);
    rot[5] = F(obj, 0x24);
    rot[6] = F(obj, 0x28);
    rot[7] = F(obj, 0x2C);
    f32 s = (f32)sin((double)half);
    rot[4] *= s;
    rot[5] *= s;
    rot[6] *= s;
    fn_1_17E3C(out, rot, (char*)bodyOf(k) + 0x40);
    q[0] = out[0];
    q[1] = out[1];
    q[2] = out[2];
    q[3] = out[3];
    fn_1_37C78(bodyOf(k), q);
}

// Push the body along its +0x20 axis by amount (plus its +0x70 vector).
static void pushAxis(void* k, f32 amount) {
    void* obj = bodyOf(k);
    f32 v[4];
    v[0] = F(obj, 0x20) * amount;
    v[1] = F(obj, 0x24) * amount;
    v[2] = F(obj, 0x28) * amount;
    v[3] = F(obj, 0x2C);
    v[0] += F(obj, 0x70);
    v[1] += F(obj, 0x74);
    v[2] += F(obj, 0x78);
    fn_1_8B78C(obj, v);
}

// fn_1_90774: integrates the spin at +0x480 (limited by +0x484*dt) and the
// drive input into a rotation about the body axis, then pushes along it.
extern "C" void fn_1_90774(void* k, f32 dt) {
    f32 spin;
    f32 gain = F(k, 0x3E4);
    f32 g = F(k, 0x3F4);
    f32 base = F(k, 0x478) * gain;
    if (g > 0.0f) {
        spin = gain * (F(k, 0xC4) * g) + base;
    } else {
        spin = gain * (F(k, 0xC8) * F(k, 0x3EC)) + base;
    }
    if (F(k, 0x42C) < 1.0f) {
        switch (I(k, 0x3E0)) {
        case 2:
            if (F(k, 0x3EC) < 0.1f || g > 0.1f) spin = 0.0f;
            break;
        case 3:
            if (F(k, 0x3F0) < 0.1f || g > 0.1f) spin = 0.0f;
            break;
        default:
            spin = 0.0f;
            break;
        }
    }
    f32 v = F(k, 0x480);
    if (absf(v) > 0.01f) {
        v = clampTo(v, F(k, 0x484) * dt);
        F(k, 0x480) = F(k, 0x480) - v;
        if (B(k, 0x48C) != 0) {
            f32 w = F(k, 0x488);
            if (absf(w) > 0.0f) {
                spinBody(k, 0.5f * (spin * dt + v * w));
            }
        }
        spin -= v / dt;
    }
    if (absf(spin) > 0.0f) pushAxis(k, spin);
}

// fn_1_90AC4: like fn_1_90774 but always rotates, and flips the sign of the
// drive when the body is airborne (+0x42C > 2) and pointing against +0x50.
extern "C" void fn_1_90AC4(void* k, f32 dt) {
    f32 gain = F(k, 0x3E4);
    f32 g = F(k, 0x3F4);
    f32 base = F(k, 0x47C) * gain;
    f32 spin;
    if (g > 0.0f) {
        spin = gain * (F(k, 0xC4) * g) + base;
    } else {
        spin = gain * (F(k, 0xC8) * F(k, 0x3EC)) + base;
    }
    if (F(k, 0x42C) > 2.0f) {
        void* obj = bodyOf(k);
        f32 d = F(obj, 0x18) * F(obj, 0x58) +
                (F(obj, 0x10) * F(obj, 0x50) + F(obj, 0x14) * F(obj, 0x54));
        if (d < -0.5f) spin *= -1.0f;
    }
    f32 v = F(k, 0x480);
    f32 ang = spin * dt;
    if (absf(v) > 0.01f) {
        v = clampTo(v, F(k, 0x484) * dt);
        spin -= v / dt;
        F(k, 0x480) = F(k, 0x480) - v;
        if (B(k, 0x48C) != 0) {
            f32 w = F(k, 0x488);
            if (absf(w) > 0.0f) ang += v * w;
        }
    }
    spinBody(k, 0.5f * ang);
    if (absf(spin) > 0.0f) pushAxis(k, spin);
}

// fn_1_90DB8: set the spin target (+0x480), its rate (+0x484), flag, +0x488.
extern "C" void fn_1_90DB8(void* k, u8 flag, f32 rate, f32 target, f32 coupling) {
    F(k, 0x480) = target;
    F(k, 0x484) = rate;
    B(k, 0x48C) = flag;
    F(k, 0x488) = coupling;
}

extern "C" void fn_1_90DCC(void* k) {
    F(k, 0x480) = 0.0f;
    F(k, 0x484) = 0.0f;
    B(k, 0x48C) = 0;
    F(k, 0x488) = 0.0f;
}

// fn_1_90DEC: when +0x42C is above +0xE8, push the body down its +0x50 axis
// by the clamped excess (scaled by +0xEC, capped at +0xF0).
extern "C" void fn_1_90DEC(void* k) {
    f32 h = F(k, 0x42C);
    f32 ref = F(k, 0xE8);
    if (h <= ref) return;
    f32 sp = F(k, 0x3E4);
    if (sp < 0.0f) sp = -sp;
    f32 d = (h - ref) * sp;
    if (d <= 0.0f) return;
    f32 cap = F(k, 0xF0);
    f32 m = d * F(k, 0xEC);
    if (m < cap) cap = m;
    void* obj = bodyOf(k);
    f32 s = -(cap * F(PT(obj, 0x94), 0x1B0));
    addVel(obj, F(obj, 0x50) * s, F(obj, 0x54) * s, F(obj, 0x58) * s);
}

// fn_1_90EDC: eases the target vector v toward +0x4F4 over the timer at
// +0x4EC, then applies grip impulses along the body's +0x30 and +0x10
// axes: each cancels the velocity component (clamped by v[0] / v[1]) and
// the +0x10 axis gets an extra push of min(|v0 clamp|, v[2]).
extern "C" void fn_1_90EDC(void* k, f32* v, f32 dt) {
    f32 t = F(k, 0x4EC);
    if (t > dt) {
        F(k, 0x4EC) = t - dt;
        if (B(k, 0x4F0) != 0) {
            f32 r = F(k, 0x4EC);
            f32 f = r * (1.0f / r);
            v[0] = f * (F(k, 0x4F4) - v[0]) + v[0];
            v[1] = f * (F(k, 0x4F8) - v[1]) + v[1];
            v[2] = f * (F(k, 0x4FC) - v[2]) + v[2];
        } else {
            v[0] = F(k, 0x4F4);
            v[1] = F(k, 0x4F8);
            v[2] = F(k, 0x4FC);
        }
    } else {
        F(k, 0x4EC) = 0.0f;
    }

    void* obj = bodyOf(k);
    f32 a = (F(obj, 0x48) * F(obj, 0x38) +
             (F(obj, 0x40) * F(obj, 0x30) + F(obj, 0x44) * F(obj, 0x34))) / dt;
    f32 c = v[0];
    f32 m = a < c ? a : c;
    if (m > -c) {
        if (a < c) c = a;
    } else {
        c = -c;
    }
    f32 s = -c * F(PT(obj, 0x94), 0x1B0);
    addVel(obj, F(obj, 0x30) * s, F(obj, 0x34) * s, F(obj, 0x38) * s);

    f32 ac = absf(c);
    if (!(ac < v[2])) ac = v[2];
    obj = bodyOf(k);
    s = ac * F(PT(obj, 0x94), 0x1B0);
    addVel(obj, F(obj, 0x10) * s, F(obj, 0x14) * s, F(obj, 0x18) * s);

    c = v[1];
    obj = bodyOf(k);
    a = (F(obj, 0x48) * F(obj, 0x18) +
         (F(obj, 0x40) * F(obj, 0x10) + F(obj, 0x44) * F(obj, 0x14))) / dt;
    m = a < c ? a : c;
    if (m > -c) {
        if (a < c) c = a;
    } else {
        c = -c;
    }
    s = -c * F(PT(obj, 0x94), 0x1B0);
    addVel(obj, F(obj, 0x10) * s, F(obj, 0x14) * s, F(obj, 0x18) * s);
}

// fn_1_911D0: arm the ease timer (+0x4EC) toward p; a zero time clears it.
extern "C" void fn_1_911D0(void* k, f32* p, u8 mode, f32 time) {
    if (time == 0.0f) {
        fn_1_91224(k);
        return;
    }
    F(k, 0x4EC) = time;
    B(k, 0x4F0) = mode;
    F(k, 0x4F4) = p[0];
    F(k, 0x4F8) = p[1];
    F(k, 0x4FC) = p[2];
}

extern "C" void fn_1_91224(void* k) {
    F(k, 0x4EC) = 0.0f;
    B(k, 0x4F0) = 1;
}

// fn_1_9123C: pick the grip vector (b when the body's +0x10..0x18 . +0x50..
// 0x58 is <= +0xCC, else a), scale it by the +0x424 tuning block, damp x by
// the drift +0x3F4 and, on the ramp flag +0x451, by the blend of +0x438
// between +0x2D8 and +0x2D4.
extern "C" void fn_1_9123C(void* k, f32* out, f32* a, f32* b) {
    void* obj = bodyOf(k);
    f32 d = F(obj, 0x18) * F(obj, 0x58) +
            (F(obj, 0x10) * F(obj, 0x50) + F(obj, 0x14) * F(obj, 0x54));
    f32* src = d <= F(k, 0xCC) ? b : a;
    out[0] = src[0];
    out[1] = src[1];
    out[2] = src[2];
    void* tune = PT(k, 0x424);
    out[0] = out[0] * F(tune, 0x18);
    out[1] = out[1] * F(tune, 0x1C);
    out[2] = out[2] * F(tune, 0x18);
    out[0] = (1.0f - F(k, 0x3F4)) * out[0];
    if (B(k, 0x451) == 0) return;
    f32 h = F(k, 0x438);
    f32 lo = F(k, 0x2D8);
    if (!(h <= lo)) return;
    f32 hi = F(k, 0x2D4);
    f32 t;
    if (h <= hi) {
        t = 1.0f;
    } else {
        t = (h - lo) / (hi - lo);
    }
    f32 s = 1.0f - F(k, 0x2DC) * t;
    out[0] = s * out[0];
    out[2] = s * out[2];
}

// fn_1_91368: retail only compares +0x42C against +0x2E4 / +0x2E8 and
// returns through cr0 (no value in r3); nothing observable in C.
extern "C" void fn_1_91368(void* k) {
    (void)k;
}

static inline f32 len3p(const u8* g) {
    return sqrtf(F(g, 0x30) * F(g, 0x30) + F(g, 0x34) * F(g, 0x34) +
                 F(g, 0x38) * F(g, 0x38));
}

// fn_1_91384: ground/air force accumulation into obj+0x94 +0x80.
//  +0x428 != 0: engine force along one of two directions chosen by
//    +0x3E0 / +0x42C, scaled by the world vector length at lbl_1_bss_60E68;
//  else: braking along the body axis (+0x20) and push along the world vector.
// Retail leaves w of the fn_1_197278 input vector uninitialised (garbage).
extern "C" void fn_1_91384(void* k) {
    if (B(k, 0x428) != 0) {
        int mode = I(k, 0x3E0);
        f32 force;
        bool boosted = mode == 4 && F(k, 0x490) > 0.0f;
        if (mode == 4 && (!boosted || !(F(k, 0x498) > F(k, 0xA4)))) {
            force = F(k, 0x9C);
        } else {
            force = F(k, 0x98);
        }
        if (B(k, 0x402) == 0) force *= F(k, 0x460);

        if (F(k, 0x42C) < F(k, 0x8C) || mode == 4) {
            int idx = I(k, 0x464);
            if (idx != -1) {
                u32 h = *(u32*)((char*)PT(PT(PT(k, 0xA8), 0x8), 0x10) + idx * 4);
                if (h == 0 || fn_8005A5AC(h, lbl_1_bss_4A10C) == 0) h = 0;
                void* p = PT(bodyOf(k), 0x94);
                f32 in[4];
                f32 out[4];
                in[0] = F(p, 0x30);
                in[1] = F(p, 0x34);
                in[2] = F(p, 0x38);
                in[3] = 0.0f; // uninitialised in retail
                fn_1_197278(h, I(k, 0x468), in, out);
                f32 len = len3p(lbl_1_bss_60E68);
                f32 s = force * F(PT(bodyOf(k), 0x94), 0x1B0) * len;
                addVel(bodyOf(k), out[0] * s, out[1] * s, out[2] * s);
                return;
            }
        }
        f32 d[4];
        d[0] = F(k, 0x410);
        d[1] = F(k, 0x414);
        d[2] = F(k, 0x418);
        d[3] = F(k, 0x41C);
        f32 len = len3p(lbl_1_bss_60E68);
        f32 s = -1.0f * force * F(PT(bodyOf(k), 0x94), 0x1B0) * len;
        addVel(bodyOf(k), d[0] * s, d[1] * s, d[2] * s);
        return;
    }

    f32 brake;
    f32 push;
    if (B(k, 0x402) != 0) {
        brake = F(k, 0xA0);
        push = F(k, 0x94);
    } else {
        brake = 0.0f;
        push = F(k, 0x90) * F(k, 0x460);
    }
    if (brake > 0.0f) {
        void* obj = bodyOf(k);
        f32 len = len3p(lbl_1_bss_60E68);
        f32 s = -1.0f * brake * F(PT(obj, 0x94), 0x1B0) * len;
        addVel(bodyOf(k), F(obj, 0x20) * s, F(obj, 0x24) * s, F(obj, 0x28) * s);
    }
    if (push > 0.0f) {
        void* obj = bodyOf(k);
        f32 s = push * F(PT(obj, 0x94), 0x1B0);
        addVel(obj, F(lbl_1_bss_60E68, 0x30) * s, F(lbl_1_bss_60E68, 0x34) * s,
               F(lbl_1_bss_60E68, 0x38) * s);
    }
}
