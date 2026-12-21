// REL unit .text 0x8DF38..0x8F994 (Kart physics): the drift-slide / hop state
// handlers of the kart state machine and their per-frame ticks. `self` is the
// kart object; field offsets and call argument lists were read from the retail
// disassembly (build/GCNE7D/main_rel/asm/auto/tu_08df38.s before the carve).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, offsets and float
// updates as retail; mwcc schedules the vector temporaries differently.
//
//   self+0x2C -> pointer to the physics body pointer ("body" below)
//   body+0x94 -> collision object, +0x80..0x88 accumulated impulse
//   self+0x3E0 state id, 0x3E4/0x3E8 steering inputs, 0x3EC/0x3F0/0x3F4 timers

#include "fake_tgmath.h"

typedef unsigned char u8;
typedef signed int s32;
typedef float f32;

#define U8(p, off) (*(u8*)((u8*)(p) + (off)))
#define S32(p, off) (*(s32*)((u8*)(p) + (off)))
#define F32(p, off) (*(f32*)((u8*)(p) + (off)))
#define PTR(p, off) (*(u8**)((u8*)(p) + (off)))
#define BODY(self) (*(u8**)PTR(self, 0x2C))

extern "C" f32 lbl_1_bss_68C50[4];
extern "C" u8* lbl_1_bss_60E68;
extern "C" u8* lbl_1_bss_27C0;
extern "C" u8* lbl_1_bss_28B0;
extern "C" u8 lbl_1_rodata_180[];

extern "C" void fn_1_2319B8(void*, void*);
extern "C" s32 fn_1_232BAC(void*, void*, void*, s32, s32);
extern "C" void fn_1_37C78(void*, void*);
extern "C" void fn_1_8B78C(void*, void*);
extern "C" void fn_1_8C9C8(void*, s32, s32);
extern "C" void fn_1_90774(void*, f32);
extern "C" void fn_1_90AC4(void*, f32);
extern "C" void fn_1_90DCC(void*);
extern "C" void fn_1_90DEC(void*, f32);
extern "C" void fn_1_90EDC(void*, void*, f32);
extern "C" void fn_1_91224(void*);
extern "C" void fn_1_9123C(void*, void*, void*, void*);
extern "C" void fn_1_91368(void*);
extern "C" void fn_1_91384(void*);
extern "C" void fn_1_91978(void*);
// the float is whatever f1 held at the retail call site (callee reads f1)
extern "C" void fn_1_92038(void*, s32, f32);
extern "C" void fn_1_92274(void*, f32);
extern "C" void fn_1_9297C(void*);
extern "C" void fn_1_929F4(void*, f32);
extern "C" void fn_1_92FC4(void*, void*, f32);
extern "C" void fn_1_93360(void*);
extern "C" void fn_1_9339C(void*, void*, f32);
extern "C" f32 fn_1_93518(void*, void*, f32);
extern "C" f32 fn_1_942A4(void*);
extern "C" u8 fn_1_C15BC(s32, s32);
extern "C" double fn_80082188(double);  // DOL acos wrapper

static inline f32 ABS(f32 x) { return x < 0.0f ? -x : x; }
static inline f32 MIN(f32 a, f32 b) { return a < b ? a : b; }
static inline f32 CLAMP(f32 d, f32 lo, f32 hi) {
    // retail order: min(d, hi) first, then the lower bound wins
    f32 v = MIN(d, hi);
    return v > lo ? v : lo;
}

static inline f32 dot3(const u8* a, int oa, const u8* b, int ob) {
    return F32(a, oa + 8) * F32(b, ob + 8) +
           (F32(a, oa) * F32(b, ob) + F32(a, oa + 4) * F32(b, ob + 4));
}

static inline void loadVec(f32* v) {
    v[0] = lbl_1_bss_68C50[0];
    v[1] = lbl_1_bss_68C50[1];
    v[2] = lbl_1_bss_68C50[2];
    v[3] = lbl_1_bss_68C50[3];
}

// Adds `n * k` (xyz) to the impulse accumulator of the collision object.
static inline void pushImpulse(u8* col, const f32* n, f32 k) {
    F32(col, 0x80) += n[0] * k;
    F32(col, 0x84) += n[1] * k;
    F32(col, 0x88) += n[2] * k;
}

// Reads self (r3 is live on entry: retail never loads it).
extern "C" void fn_1_8DF38(u8* self) {
    s32 flag = 0;
    F32(self, 0x498) = 0.0f;
    if (S32(self, 0x3E0) == 4 && U8(self, 0x451) != 0) {
        flag = 1;
    }
    U8(self, 0x494) = (u8)flag;
    U8(self, 0x495) = 0;
}

extern "C" s32 fn_1_8DF78(u8* self) {
    if (F32(self, 0x42C) < F32(self, 0x13C)) {
        return 2;
    }
    u8* body = BODY(self);
    if (dot3(body, 0x10, body, 0x50) < -0.5f) {
        return 2;
    }
    if (U8(self, 0x3F8) != 0) {
        U8(self, 0x4B1) = 1;
    } else if (U8(self, 0x3FA) != 0) {
        U8(self, 0x4B1) = 0;
    } else {
        return 2;
    }
    F32(self, 0x49C) = 0.0f;
    S32(self, 0x4A0) = 0;
    S32(self, 0x4A4) = 0;
    F32(self, 0x4AC) = 0.0f;
    U8(self, 0x4B0) = 1;
    F32(self, 0x550) = 0.0f;
    return 0;
}

extern "C" s32 fn_1_8E03C(u8* self, s32 state, f32* angle) {
    if (state == 7) {
        return 0;
    }
    u8* body = BODY(self);
    f32 up[4];
    f32 dotUp = dot3(body, 0x20, body, 0x50);
    up[0] = F32(body, 0x20);
    up[1] = F32(body, 0x24);
    up[2] = F32(body, 0x28);
    up[3] = F32(body, 0x2C);
    if (ABS(dotUp) < 0.9f) {
        f32 k = -dotUp;
        up[0] = F32(body, 0x20) * k + F32(body, 0x50);
        up[1] = F32(body, 0x24) * k + F32(body, 0x54);
        up[2] = F32(body, 0x28) * k + F32(body, 0x58);
        f32 l2 = up[2] * up[2] + (up[0] * up[0] + up[1] * up[1]);
        f32 len = sqrtf(l2);
        if (len != 0.0f) {
            f32 s = 1.0f / len;
            up[0] *= s;
            up[1] *= s;
            up[2] *= s;
        }
    } else {
        up[0] = F32(body, 0x10);
        up[1] = F32(body, 0x14);
        up[2] = F32(body, 0x18);
        up[3] = F32(body, 0x1C);
    }
    if (angle != 0) {
        F32(self, 0x4B4) = *angle;
    } else {
        F32(self, 0x4B4) = F32(self, 0x1B8);
    }
    F32(self, 0x4B8) = F32(self, 0x4B4);
    if (state != 3 && F32(self, 0x42C) > 5.0f) {
        u8* b = BODY(self);
        f32 d = up[2] * F32(b, 0x18) + (up[0] * F32(b, 0x10) + up[1] * F32(b, 0x14));
        if (!(d < 1.0f)) {
            d = 1.0f;
        }
        f32 r = -1.0f;
        if (d > -1.0f) {
            r = d;
        }
        F32(self, 0x4B8) = F32(self, 0x4B8) - (f32)fn_80082188(r);
    }
    u8* b2 = BODY(self);
    if (up[2] * F32(b2, 0x38) + (up[0] * F32(b2, 0x30) + up[1] * F32(b2, 0x34)) < 0.0f) {
        F32(self, 0x4B8) = -F32(self, 0x4B8);
    }
    fn_1_9297C(self);
    fn_1_91224(self);
    fn_1_90DCC(self);
    return 0;
}

extern "C" s32 fn_1_8E328(u8* self) {
    f32 a[4];
    f32 b[4];
    fn_1_2319B8(lbl_1_bss_60E68, BODY(self));
    loadVec(a);
    fn_1_37C78(BODY(self), a);
    loadVec(b);
    fn_1_8B78C(BODY(self), b);
    fn_1_9297C(self);
    F32(self, 0x500) = 0.0f;
    return 0;
}

extern "C" s32 fn_1_8E404(u8* self) {
    fn_1_93360(self);  // retail passes r3 (self) through unchanged
    F32(self, 0x548) = F32(self, 0x37C);
    return 0;
}

extern "C" s32 fn_1_8E43C(u8* self) {
    f32 a[4];
    f32 b[4];
    fn_1_2319B8(lbl_1_bss_60E68, BODY(self));
    loadVec(a);
    fn_1_8B78C(BODY(self), a);
    loadVec(b);
    fn_1_37C78(BODY(self), b);
    U8(self, 0x402) = 0;
    F32(self, 0x434) = 0.0f;
    F32(self, 0x438) = 0.0f;
    F32(self, 0x440) = lbl_1_bss_68C50[0];
    F32(self, 0x444) = lbl_1_bss_68C50[1];
    F32(self, 0x448) = lbl_1_bss_68C50[2];
    F32(self, 0x44C) = lbl_1_bss_68C50[3];
    U8(self, 0x450) = 0;
    U8(self, 0x451) = 0;
    F32(self, 0x434) = 0.0f;
    F32(self, 0x454) = 0.0f;
    U8(self, 0x458) = 0;
    F32(self, 0x45C) = 1.0f;
    U8(self, 0x495) = 0;
    fn_1_9297C(self);
    return 0;
}

extern "C" void fn_1_8E570(u8* self, f32 dt) {
    f32 v[4];
    loadVec(v);
    fn_1_37C78(BODY(self), v);
    fn_1_9339C(self, self + 0x278, dt);
    u8 r;
    if (lbl_1_bss_27C0 != 0) {
        r = lbl_1_rodata_180[S32(lbl_1_bss_27C0, 0x124)];
    } else {
        r = lbl_1_rodata_180[S32(lbl_1_bss_28B0, 0x24C)];
    }
    if (r != 0) {
        f32 t = 2.0f * (fn_1_942A4(self) - 0.5f);
        if (t > 0.0f) {
            f32 f2 = F32(self, 0x298);
            fn_1_92038(self, 7, f2 + (t * (F32(self, 0x290) * t) + F32(self, 0x294) * t));
        }
        fn_1_8C9C8(self, 2, 0);
    }
}


extern "C" void fn_1_8E6B8(u8* self, f32 dt) {
    f32 v[4];
    f32 w[4];
    fn_1_91384(self);
    fn_1_91978(self);
    if (S32(self, 0x3E0) == 3) {
        F32(self, 0x3E4) = F32(self, 0x3E4) * -1.0f;
        F32(self, 0x3E8) = F32(self, 0x3E8) * -1.0f;
        if (F32(self, 0x3F0) > 0.0f) {
            U8(self, 0x429) = 1;
            if (F32(self, 0x3EC) > 0.0f) {
                F32(self, 0x3F0) = 0.0f;
            }
            u8* body = BODY(self);
            f32 room = F32(self, 0x78) - F32(self, 0x42C);
            f32 t = F32(self, 0x3F0) * F32(self, 0x84) *
                    fn_1_93518(self, body, -F32(body, 0x18)) * dt;
            if (t < room) {
                room = t;
            }
            u8* b2 = BODY(self);
            f32 f1 = room * F32(PTR(b2, 0x94), 0x1B0);
            if (f1 > 0.0f) {
                f32 n[3] = {F32(b2, 0x10), F32(b2, 0x14), F32(b2, 0x18)};
                pushImpulse(PTR(b2, 0x94), n, -f1 / dt);
            }
        } else {
            U8(self, 0x429) = 0;
        }
        f32 m = F32(self, 0x3F4);
        if (!(m > F32(self, 0x3EC))) {
            m = F32(self, 0x3EC);
        }
        f32 sp = F32(self, 0x88) * m;
        u8* p38 = PTR(self, 0x38);
        if (p38 == 0 || fn_1_C15BC(S32(p38, 0x88), 2) == 0) {
            sp *= F32(PTR(self, 0x424), 0x14);
        }
        f32 lim = sp * dt;
        if (lim >= F32(self, 0x42C)) {
            if (F32(self, 0x490) <= 0.0f) {
                loadVec(v);
                fn_1_37C78(BODY(self), v);
            }
            if (F32(self, 0x3EC) > 0.0f && F32(self, 0x3F0) <= 0.0f) {
                fn_1_8C9C8(self, 2, 0);
            }
        } else if (lim > 0.0f) {
            u8* b3 = BODY(self);
            f32 n[3] = {F32(b3, 0x50), F32(b3, 0x54), F32(b3, 0x58)};
            pushImpulse(PTR(b3, 0x94), n, -(lim * F32(PTR(b3, 0x94), 0x1B0)) / dt);
        }
        u8* b4 = BODY(self);
        if (dot3(b4, 0x10, b4, 0x50) > 0.5f && F32(self, 0x3EC) > 0.0f &&
            F32(self, 0x3F0) <= 0.0f) {
            fn_1_8C9C8(self, 2, 0);
        }
    } else {
        U8(self, 0x429) = 0;
        f32 timer = F32(self, 0x3EC);
        if (timer > 0.0f) {
            if (F32(self, 0x3F4) > 0.0f) {
                F32(self, 0x3EC) = timer * 0.25f;
            }
            u8* body = BODY(self);
            f32 room = F32(self, 0x470) - F32(self, 0x42C);
            f32 t = F32(self, 0x3EC) * F32(self, 0x474) *
                    fn_1_93518(self, body, F32(body, 0x18)) * dt;
            if (t < room) {
                room = t;
            }
            u8* b2 = BODY(self);
            f32 f1 = room * F32(PTR(b2, 0x94), 0x1B0);
            if (f1 > 0.0f) {
                f32 n[3] = {F32(b2, 0x10), F32(b2, 0x14), F32(b2, 0x18)};
                pushImpulse(PTR(b2, 0x94), n, f1 / dt);
            }
        }
        f32 m = F32(self, 0x3F4);
        if (!(m > F32(self, 0x3F0))) {
            m = F32(self, 0x3F0);
        }
        f32 sp = F32(self, 0x88) * m;
        u8* p38 = PTR(self, 0x38);
        if (p38 == 0 || fn_1_C15BC(S32(p38, 0x88), 2) == 0) {
            sp *= F32(PTR(self, 0x424), 0x14);
        }
        f32 lim = sp * dt;
        if (lim >= F32(self, 0x42C)) {
            if (F32(self, 0x490) <= 0.0f) {
                loadVec(v);
                fn_1_37C78(BODY(self), v);
            }
            if (F32(self, 0x3F0) > 0.0f) {
                if (F32(self, 0x3EC) <= 0.0f && !(F32(self, 0x4C8) > 0.0f)) {
                    F32(self, 0x42C) = lim;
                    fn_1_8C9C8(self, 3, 0);
                }
            }
        } else if (lim > 0.0f) {
            u8* b3 = BODY(self);
            f32 n[3] = {F32(b3, 0x50), F32(b3, 0x54), F32(b3, 0x58)};
            pushImpulse(PTR(b3, 0x94), n, -(lim * F32(PTR(b3, 0x94), 0x1B0)) / dt);
        }
        u8* b4 = BODY(self);
        if (dot3(b4, 0x10, b4, 0x50) < -0.5f) {
            if (F32(self, 0x3EC) <= 0.0f && F32(self, 0x3F0) > 0.0f &&
                !(F32(self, 0x4C8) > 0.0f)) {
                fn_1_8C9C8(self, 3, 0);
            }
        }
        fn_1_91368(self);
    }
    fn_1_92274(self, dt);
    fn_1_90774(self, dt);
    fn_1_90DEC(self, dt);
    fn_1_9123C(self, v, self + 0xDC, self + 0xD0);
    w[0] = v[0];
    w[1] = v[1];
    w[2] = v[2];
    fn_1_90EDC(self, w, dt);
    fn_1_929F4(self, dt);
    fn_1_92FC4(self, self + 0x510, dt);
    if (U8(self, 0x402) == 0) {
        fn_1_8C9C8(self, 4, 0);
    }
}

extern "C" void fn_1_8EDD4(u8* self, f32 dt) {
    f32 a[4];
    f32 b[4];
    f32 v[4];
    if (U8(self, 0x402) != 0) {
        if ((U8(self, 0x3F8) != 0 || U8(self, 0x3FA) != 0) && F32(self, 0x498) > 0.1f) {
            f32 steer = F32(self, 0x3E8);
            f32 lim = F32(self, 0x138);
            if (steer >= lim) {
                fn_1_8C9C8(self, 6, 0);
            } else if (steer <= -lim) {
                fn_1_8C9C8(self, 5, 0);
            } else {
                fn_1_8C9C8(self, 2, 0);
            }
        } else {
            fn_1_8C9C8(self, 2, 0);
        }
    }
    F32(self, 0x498) = F32(self, 0x498) + dt;
    fn_1_91384(self);
    fn_1_92274(self, dt);
    fn_1_90AC4(self, dt);
    v[0] = F32(self, 0x100);
    v[1] = F32(self, 0x104);
    v[2] = F32(self, 0x108);
    if (F32(self, 0x42C) <= F32(self, 0xFC)) {
        v[1] = 0.0f;
    }
    fn_1_90EDC(self, v, dt);
    if (U8(self, 0x494) == 0 && U8(self, 0x495) == 0) {
        u8* body = BODY(self);
        u8* col = PTR(body, 0x94);
        f32 s = -F32(self, 0x310);
        b[0] = F32(body, 0x20) * s;
        b[1] = F32(body, 0x24) * s;
        b[2] = F32(body, 0x28) * s;
        b[3] = F32(body, 0x2C);
        a[0] = F32(col, 0x30);
        a[1] = F32(col, 0x34);
        a[2] = F32(col, 0x38);
        a[3] = F32(col, 0x3C);
        b[0] += a[0];
        b[1] += a[1];
        b[2] += a[2];
        if (fn_1_232BAC(PTR(lbl_1_bss_60E68, 0x74), a, b, 0, 0) == 0) {
            U8(self, 0x495) = 1;
        }
    }
    fn_1_929F4(self, dt);
    fn_1_92FC4(self, self + 0x510, dt);
}

extern "C" void fn_1_8F050(u8* self, f32 dt) {
    f32 n[4];
    f32 tgt[4];
    f32 w[4];
    f32 v[4];
    u8 held = U8(self, 0x4B1);
    if ((held != 0 && U8(self, 0x3F8) == 0) || (held == 0 && U8(self, 0x3FA) == 0)) {
        fn_1_8C9C8(self, 2, 0);
    }
    if (F32(self, 0x42C) < F32(self, 0x13C)) {
        fn_1_8C9C8(self, 2, 0);
    }
    if (F32(self, 0x3F4) > 0.1f) {
        fn_1_8C9C8(self, 2, 0);
    }
    f32 steer = F32(self, 0x3E8);
    if (ABS(steer) > 0.1f) {
        F32(self, 0x4AC) = dt * steer + F32(self, 0x4AC);
    } else {
        f32 cur = F32(self, 0x4AC);
        f32 step = F32(self, 0x148) * dt;
        if (cur < -step) {
            F32(self, 0x4AC) = cur + step;
        } else if (cur > step) {
            F32(self, 0x4AC) = cur - step;
        } else {
            F32(self, 0x4AC) = 0.0f;
        }
    }
    f32 lean = F32(self, 0x4AC);
    if (ABS(lean) > F32(self, 0x14C)) {
        s32 st = S32(self, 0x3E0);
        if (st == 5 && lean < 0.0f) {
            fn_1_8C9C8(self, 7, 0);
        } else if (st == 6 && F32(self, 0x4AC) > 0.0f) {
            fn_1_8C9C8(self, 7, 0);
        } else {
            fn_1_8C9C8(self, 2, 0);
        }
    }
    F32(self, 0x49C) = F32(self, 0x49C) + dt;
    if ((U8(self, 0x3F9) != 0 || U8(self, 0x3FB) != 0) && S32(self, 0x4A0) < S32(self, 0x144) &&
        F32(self, 0x49C) <= F32(self, 0x140)) {
        f32 t2 = 2.0f * (fn_1_942A4(self) - 0.5f);
        if (t2 > 0.0f) {
            f32 kick = F32(self, 0x178) + (t2 * (F32(self, 0x170) * t2) + F32(self, 0x174) * t2);
            switch (S32(self, 0x4A4)) {
            case 0: fn_1_92038(self, 3, kick); break;
            case 1: fn_1_92038(self, 4, kick); break;
            case 2: fn_1_92038(self, 5, kick); break;
            }
            S32(self, 0x4A4) = S32(self, 0x4A4) + 1;
            F32(self, 0x4AC) = 0.0f;
        }
        S32(self, 0x4A0) = S32(self, 0x4A0) + 1;
        F32(self, 0x49C) = 0.0f;
    }
    fn_1_91384(self);
    fn_1_91978(self);
    if (F32(self, 0x3EC) > 0.0f) {
        u8* body = BODY(self);
        f32 room = F32(self, 0x470) - F32(self, 0x42C);
        f32 t = F32(self, 0x3EC) * F32(self, 0x474) * fn_1_93518(self, body, F32(body, 0x58)) * dt;
        if (t < room) {
            room = t;
        }
        u8* b2 = BODY(self);
        f32 f0 = room * F32(PTR(b2, 0x94), 0x1B0);
        if (f0 > 0.0f) {
            n[0] = F32(b2, 0x50);
            n[1] = F32(b2, 0x54);
            n[2] = F32(b2, 0x58);
            n[3] = F32(b2, 0x5C);
            if (U8(self, 0x428) == 0) {
                n[2] = 0.0f;
                f32 l2 = n[2] * n[2] + (n[0] * n[0] + n[1] * n[1]);
                if (l2 > 0.1f) {
                    f32 len = sqrtf(l2);
                    if (len != 0.0f) {
                        f32 s = 1.0f / len;
                        n[0] *= s;
                        n[1] *= s;
                        n[2] *= s;
                    }
                }
            }
            pushImpulse(PTR(BODY(self), 0x94), n, f0 / dt);
        }
    }
    u8* b3 = BODY(self);
    f32 dotUp = dot3(b3, 0x10, b3, 0x50);
    f32 ang = (f32)fn_80082188(dotUp);
    u8* b4 = BODY(self);
    f32 signedAng = ang;
    if (dot3(b4, 0x30, b4, 0x50) > 0.0f) {
        signedAng = -ang;
    }
    f32 maxA = F32(self, 0x17C);
    f32 clampA = MIN(ABS(signedAng), maxA);
    f32 res = F32(self, 0x180);
    if (clampA > res) {
        res = MIN(ABS(signedAng), maxA);
    }
    F32(self, 0x4A8) = res;
    f32 lo = F32(self, 0x180);
    F32(self, 0x4A8) = (F32(self, 0x4A8) - lo) / (F32(self, 0x17C) - lo);
    F32(self, 0x4A8) = 2.0f * F32(self, 0x4A8) - 1.0f;
    fn_1_92274(self, dt);
    f32 d;
    if (S32(self, 0x3E0) == 6) {
        f32 base = F32(self, 0x180);
        f32 target = -(((0.5f * F32(self, 0x3E4) + 0.5f) * (F32(self, 0x17C) - base)) + base);
        d = signedAng - target;
        if (U8(self, 0x4B0) != 0) {
            f32 hys = F32(self, 0x150);
            d = CLAMP(d, dt * -(F32(self, 0x184) + hys), dt * (F32(self, 0x188) + hys));
            if (ABS(d) < F32(self, 0x150) * dt) {
                U8(self, 0x4B0) = 0;
            }
        } else {
            d = CLAMP(d, -F32(self, 0x184) * dt, F32(self, 0x188) * dt);
        }
    } else {
        f32 base = F32(self, 0x180);
        f32 target = ((-0.5f * F32(self, 0x3E4) + 0.5f) * (F32(self, 0x17C) - base)) + base;
        d = signedAng - target;
        if (U8(self, 0x4B0) != 0) {
            f32 hys = F32(self, 0x150);
            d = CLAMP(d, dt * -(F32(self, 0x188) + hys), dt * (F32(self, 0x184) + hys));
            if (ABS(d) < F32(self, 0x150) * dt) {
                U8(self, 0x4B0) = 0;
            }
        } else {
            d = CLAMP(d, -F32(self, 0x188) * dt, F32(self, 0x184) * dt);
        }
    }
    f32 rate = d / dt;
    u8* b5 = BODY(self);
    tgt[0] = F32(b5, 0x20) * rate;
    tgt[1] = F32(b5, 0x24) * rate;
    tgt[2] = F32(b5, 0x28) * rate;
    tgt[3] = F32(b5, 0x2C);
    tgt[0] += F32(b5, 0x70);
    tgt[1] += F32(b5, 0x74);
    tgt[2] += F32(b5, 0x78);
    fn_1_8B78C(b5, tgt);
    f32 k = F32(self, 0x4A8);
    f32 a0 = F32(self, 0x198);
    f32 a1 = F32(self, 0x19C);
    f32 a2 = F32(self, 0x1A0);
    if (k > 0.0f) {
        w[0] = k * (F32(self, 0x1A4) - a0) + a0;
        w[1] = k * (F32(self, 0x1A8) - a1) + a1;
        w[2] = k * (F32(self, 0x1AC) - a2) + a2;
    } else {
        k = -k;
        w[0] = k * (F32(self, 0x18C) - a0) + a0;
        w[1] = k * (F32(self, 0x190) - a1) + a1;
        w[2] = k * (F32(self, 0x194) - a2) + a2;
    }
    f32 sc = F32(PTR(self, 0x424), 0x20);
    v[0] = w[0] * sc;
    v[1] = w[1] * sc;
    v[2] = w[2] * sc;
    fn_1_90EDC(self, v, dt);
    fn_1_92FC4(self, self + 0x510, dt);
}
