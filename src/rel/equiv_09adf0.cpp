// REL unit .text 0x9ADF0..0x9BB1C (kart physics, cold): the seven helpers of
// the kart's per-frame physics that sit between fn_1_9ACFC and fn_1_9BB1C
// (carved as auto/tu_09adf0 before this unit):
//
//   fn_1_9ADF0  gravity/drag impulse into the body velocity (0x80..0x88)
//   fn_1_9AFC0  ground-hit query through fn_1_232BAC; fills the contact fields
//   fn_1_9B1BC  two lateral impulses from the wheel frame rows (0x10.., 0x30..)
//   fn_1_9B2FC  one impulse along the 0x40 row scaled by the 0x60 factor
//   fn_1_9B394  steering/friction: turns the cross of the wheel axis and the
//               contact normal into two signed angles and applies fn_1_8B78C
//   fn_1_9B798  clamped angle between two vectors, signed by a third, with a
//               dead band of +-thr (returns 0 inside it)
//   fn_1_9B8AC  per-frame update: contact query, timestep clamp, the virtual
//               refresh calls and the two magnitudes stored at 0x80/0x84
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): every call, field offset,
// argument order and branch of the retail disassembly
// (build/GCNE7D/main_rel/asm/auto/tu_09adf0.s) is reproduced. mwcc schedules the
// float expressions differently (retail uses fmadds/fmsubs and the frsqrte
// Newton sequence; sqrtf here is the fake_tgmath equivalent), so results agree
// to float rounding, not bit for bit.
//
// Retail reads of registers nothing set in the function (documented here, the
// C side passes the same values or leaves the slot zero):
// - fn_1_9B394 stores f9 into the 4th word of its cross-product vector
//   (stack +0x3C). That word is never read, so it is not written here.
// - fn_1_9B8AC's last virtual call passes only `this`; the stale r4.. values
//   are not passed. The callee reads only `this`.
// - fn_1_9B8AC's out-slot scratch (fr+0x14) is uninitialised in retail; it is
//   zero here.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#include "fake_tgmath.h"

typedef unsigned char u8;
typedef signed int s32;
typedef float f32;

#define U8(p, off) (*(u8*)((u8*)(p) + (off)))
#define S32(p, off) (*(s32*)((u8*)(p) + (off)))
#define F32(p, off) (*(f32*)((u8*)(p) + (off)))
#define PTR(p, off) (*(void**)((u8*)(p) + (off)))
// P = *(self->0x2C): the physics body of a kart object.
#define PHYS(self) PTR(PTR((self), 0x2C), 0)
// vtable slot `off` of `obj` (obj's first word is its vtable pointer).
#define VSLOT(obj, off) (*(void**)(*(u8**)(obj) + (off)))

typedef void (*VFnII)(void*, s32, s32);
typedef void (*VFnV)(void*);

extern "C" {
extern void* lbl_1_bss_60E68;   // engine global: its +0x74 object is the contact query target
extern void* lbl_1_bss_B130;    // engine global: its +0x30 and +0x90 fields are read here
extern f32 lbl_1_bss_68C50[4];  // engine vec4 (copied before fn_1_8B78C)

double fn_80082188(double);     // acos wrapper, same as the retail DOL symbol
u8 fn_1_232BAC(void* obj, void* a, void* b, s32, s32);
u8 fn_1_13AF40(s32 list, void** out_obj, void* pos);
u8 fn_1_37860(void* s, s32 kind, void* body, void* out_a, void* out_b);
void fn_1_94C10(void* body, void* a, void* b);
void fn_1_8B78C(void* body, void* vec4);
}

// Clamp to [-1, 1] the way retail does before acos: x <= -1 gives -1, x >= 1
// gives 1, else x.
static inline f32 clamp1(f32 x) {
    if (x <= -1.0f) {
        return -1.0f;
    }
    if (x >= 1.0f) {
        return 1.0f;
    }
    return x;
}

static inline f32 acos_f(f32 c) {
    return (f32)fn_80082188((double)c);
}

// fn_1_9ADF0(self, farg0, farg1)
// farg1 != 0: body velocity += |G.xyz| * -farg1 * Q.1B0 * P.(20,24,28), where
//   G is the engine vec at lbl_1_bss_60E68 and Q = P->0x94.
// farg0 != 0: body velocity += G.xyz * farg0 * Q.1B0.
extern "C" void fn_1_9ADF0(void* self, f32 farg0, f32 farg1) {
    if (farg1 != 0.0f) {
        void* G = lbl_1_bss_60E68;
        f32 gx = F32(G, 0x30);
        f32 gy = F32(G, 0x34);
        f32 gz = F32(G, 0x38);
        f32 var = gz * gz + (gx * gx + gy * gy);
        f32 len = sqrtf(var);  // retail: sqrt only when var > 0; else var, which is 0 here

        // Retail loads the physics pointer only inside each branch.
        void* P = PHYS(self);
        f32 v0 = F32(P, 0x20);
        f32 v1 = F32(P, 0x24);
        f32 v2 = F32(P, 0x28);

        void* Q = PTR(P, 0x94);
        f32 s = (-farg1 * len) * F32(Q, 0x1B0);
        F32(Q, 0x80) = F32(Q, 0x80) + v0 * s;
        F32(Q, 0x84) = F32(Q, 0x84) + v1 * s;
        F32(Q, 0x88) = F32(Q, 0x88) + v2 * s;
    }

    if (farg0 != 0.0f) {
        void* G = lbl_1_bss_60E68;
        void* P = PHYS(self);
        void* Q = PTR(P, 0x94);
        f32 t = farg0 * F32(Q, 0x1B0);
        F32(Q, 0x80) = F32(Q, 0x80) + F32(G, 0x30) * t;
        F32(Q, 0x84) = F32(Q, 0x84) + F32(G, 0x34) * t;
        F32(Q, 0x88) = F32(Q, 0x88) + F32(G, 0x38) * t;
    }
}

// fn_1_9AFC0(self, farg0)
// Contact query: fn_1_232BAC(G->0x74, vecA, vecB) with
//   vecA = Q.(30,34,38,3C) and vecB = (P.20*-100 + Q.30, P.24*-100 + Q.34,
//   P.28*-100 + Q.38, P.2C). When it hits, the object's kind (+0x54) selects
//   the contact fields at self+0x40..0x5C.
extern "C" void fn_1_9AFC0(void* self, f32 farg0) {
    void* G = lbl_1_bss_60E68;
    void* obj = PTR(G, 0x74);

    U8(self, 0x48) = 0;
    U8(self, 0x40) = 0;
    F32(self, 0x44) = 100.0f;

    void* P = PHYS(self);
    void* Q = PTR(P, 0x94);

    f32 vA[4];
    vA[0] = F32(Q, 0x30);
    vA[1] = F32(Q, 0x34);
    vA[2] = F32(Q, 0x38);
    vA[3] = F32(Q, 0x3C);

    f32 vB[4];
    vB[0] = F32(P, 0x20) * -100.0f + vA[0];
    vB[1] = F32(P, 0x24) * -100.0f + vA[1];
    vB[2] = F32(P, 0x28) * -100.0f + vA[2];
    vB[3] = F32(P, 0x2C);

    if (fn_1_232BAC(obj, vA, vB, 0, 0)) {
        s32 k = S32(obj, 0x54);

        if (((k >= 1) && (k <= 0x18)) || ((k >= 0x18) && (k <= 0x1A))) {
            F32(self, 0x44) = F32(obj, 0x50);
            if (F32(obj, 0x50) <= farg0) {
                U8(self, 0x40) = 1;
            }
            F32(self, 0x50) = F32(obj, 0x40);
            F32(self, 0x54) = F32(obj, 0x44);
            F32(self, 0x58) = F32(obj, 0x48);
            F32(self, 0x5C) = F32(obj, 0x4C);
            U8(self, 0x48) = ((k >= 0x18) && (k <= 0x1A)) ? 1 : 0;
            return;
        }
        if ((k == 0x1C) || (k == 0x1D)) {
            F32(self, 0x44) = 1.0f;
            U8(self, 0x40) = 1;
            F32(self, 0x50) = F32(obj, 0x40);
            F32(self, 0x54) = F32(obj, 0x44);
            F32(self, 0x58) = F32(obj, 0x48);
            F32(self, 0x5C) = F32(obj, 0x4C);
        }
    }
}

// fn_1_9B1BC(self, farg0, farg1)
// Two lateral impulses into the body velocity, each along a wheel-frame row
// (P.30.. for farg0, P.10.. for farg1) and scaled by -(f * dot(row, axis)) * Q.1B0
// where the dot uses the axis (P.40, P.44, P.48).
extern "C" void fn_1_9B1BC(void* self, f32 farg0, f32 farg1) {
    void* P = PHYS(self);
    void* Q = PTR(P, 0x94);

    f32 dotA = (F32(P, 0x40) * F32(P, 0x30) + F32(P, 0x44) * F32(P, 0x34)) + F32(P, 0x48) * F32(P, 0x38);
    f32 s1 = -(farg0 * dotA) * F32(Q, 0x1B0);
    F32(Q, 0x80) = F32(Q, 0x80) + F32(P, 0x30) * s1;
    F32(Q, 0x84) = F32(Q, 0x84) + F32(P, 0x34) * s1;
    F32(Q, 0x88) = F32(Q, 0x88) + F32(P, 0x38) * s1;

    P = PHYS(self);
    Q = PTR(P, 0x94);
    f32 dotB = (F32(P, 0x40) * F32(P, 0x10) + F32(P, 0x44) * F32(P, 0x14)) + F32(P, 0x48) * F32(P, 0x18);
    f32 s2 = -(farg1 * dotB) * F32(Q, 0x1B0);
    F32(Q, 0x80) = F32(Q, 0x80) + F32(P, 0x10) * s2;
    F32(Q, 0x84) = F32(Q, 0x84) + F32(P, 0x14) * s2;
    F32(Q, 0x88) = F32(Q, 0x88) + F32(P, 0x18) * s2;
}

// fn_1_9B2FC(self, farg0)
// One impulse along (P.40, P.44, P.48), scaled by -farg0 * P.60 * Q.1B0.
extern "C" void fn_1_9B2FC(void* self, f32 farg0) {
    void* P = PHYS(self);
    void* Q = PTR(P, 0x94);

    f32 s = (-farg0 * F32(P, 0x60)) * F32(Q, 0x1B0);
    F32(Q, 0x80) = F32(Q, 0x80) + F32(P, 0x40) * s;
    F32(Q, 0x84) = F32(Q, 0x84) + F32(P, 0x44) * s;
    F32(Q, 0x88) = F32(Q, 0x88) + F32(P, 0x48) * s;
}

// fn_1_9B394(self, N, dt)
// W = cross(A, N) with A = P.(10,14,18), normalised when non-zero. The two
// signed angles th1 (N.A sign, row P.20..28) and th2 (N.P.30..38 sign, W against
// P.30..38) are scaled by k0 = min(R/dt * (1/R), 1/R) with R = self+0x3C. The
// vec4 (P.30*k1 + P.10*k2 + P.70, ..., P.3C) goes to fn_1_8B78C(P, ..).
extern "C" void fn_1_9B394(void* self, const f32* N, f32 dt) {
    f32 R = F32(self, 0x3C);
    f32 t = 1.0f / R;
    f32 ratio = t * (R / dt);
    f32 k0 = (ratio < t) ? ratio : t;

    void* P = PHYS(self);
    f32 a0 = F32(P, 0x10);
    f32 a1 = F32(P, 0x14);
    f32 a2 = F32(P, 0x18);
    f32 n0 = N[0];
    f32 n1 = N[1];
    f32 n2 = N[2];

    f32 w0 = a1 * n2 - a2 * n1;
    f32 w1 = a2 * n0 - a0 * n2;
    f32 w2 = a0 * n1 - a1 * n0;

    f32 len2 = w2 * w2 + (w0 * w0 + w1 * w1);
    if (len2 > 0.0f) {
        f32 len = sqrtf(len2);
        if (len != 0.0f) {
            f32 inv = 1.0f / len;
            w0 = w0 * inv;
            w1 = w1 * inv;
            w2 = w2 * inv;
        }
    }

    f32 e = n0 * a0 + n1 * a1 + n2 * a2;
    f32 d1 = n0 * F32(P, 0x20) + n1 * F32(P, 0x24) + n2 * F32(P, 0x28);
    f32 th1 = acos_f(clamp1(d1));
    if (e > 0.0f) {
        th1 = -th1;
    }
    f32 k1 = th1 * k0;

    f32 p30 = F32(P, 0x30);
    f32 p34 = F32(P, 0x34);
    f32 p38 = F32(P, 0x38);

    f32 g = w0 * p30 + w1 * p34 + w2 * p38;
    f32 th2 = acos_f(clamp1(g));
    f32 h = n0 * p30 + n1 * p34 + n2 * p38;
    if (h < 0.0f) {
        th2 = -th2;
    }
    f32 k2 = th2 * k0;

    f32 v[4];
    v[0] = (p30 * k1 + a0 * k2) + F32(P, 0x70);
    v[1] = (p34 * k1 + a1 * k2) + F32(P, 0x74);
    v[2] = (p38 * k1 + a2 * k2) + F32(P, 0x78);
    v[3] = F32(P, 0x3C);

    fn_1_8B78C(P, v);
}

// fn_1_9B798(unused, a, b, c, thr)
// th = acos(clamp(a.c)), negated when b.c > 0. Returns th when |th| >= thr,
// else 0. The first argument (r3) is not read by retail.
extern "C" f32 fn_1_9B798(void* unused, const f32* a, const f32* b, const f32* c, f32 thr) {
    (void)unused;
    f32 d = a[0] * c[0] + a[1] * c[1] + a[2] * c[2];
    f32 th = acos_f(clamp1(d));
    f32 bc = b[0] * c[0] + b[1] * c[1] + b[2] * c[2];
    if (bc > 0.0f) {
        th = -th;
    }
    if ((th >= thr) || (th <= -thr)) {
        return th;
    }
    return 0.0f;
}

// fn_1_9B8AC(self, farg0)
// Contact refresh and per-frame bookkeeping:
//   1. fn_1_13AF40(S.30, hit, pos) finds a hit; on a hit,
//      fn_1_37860 checks it and fn_1_94C10 + fn_1_8B78C (with a copy of the
//      lbl_1_bss_68C50 vec4) apply it to the body.
//   2. self+0x3C = min(farg0, 0.1).
//   3. Q's vtable slot 0x1C(Q, 1, 1) and the S2 method at +0x4 +0x30 run.
//   4. self+0x60 and self+0x70..0x7C copy S2's fields.
//   5. self+0x80 and self+0x84 get |row . (P.10..)| sums.
//   6. self's own vtable slot 0x34 runs.
extern "C" void fn_1_9B8AC(void* self, f32 farg0) {
    void* S = lbl_1_bss_B130;
    void* P = PHYS(self);
    void* Q = PTR(P, 0x94);

    f32 pos[4];
    pos[0] = F32(Q, 0x30);
    pos[1] = F32(Q, 0x34);
    pos[2] = F32(Q, 0x38);

    void* hit[2];       // fn_1_13AF40 writes the list node and a 0
    hit[0] = 0;
    f32 outA[4];
    f32 outB[8];        // retail leaves 0x28 bytes between this buffer and the saved regs

    if (fn_1_13AF40(S32(S, 0x30), hit, pos) != 0) {
        s32 kind = S32(PTR(hit[0], 0), 0x40);
        if (fn_1_37860(S, kind, PHYS(self), outA, outB) != 0) {
            P = PHYS(self);
            fn_1_94C10(P, outA, outB);
            f32 c30[4];
            c30[0] = lbl_1_bss_68C50[0];
            c30[1] = lbl_1_bss_68C50[1];
            c30[2] = lbl_1_bss_68C50[2];
            c30[3] = lbl_1_bss_68C50[3];
            fn_1_8B78C(P, c30);
        }
    }

    f32 d = farg0;
    if (d > 0.1f) {
        d = 0.1f;
    }
    F32(self, 0x3C) = d;

    Q = PTR(PHYS(self), 0x94);
    ((VFnII)VSLOT(Q, 0x1C))(Q, 1, 1);

    void* S2 = PTR(self, 0x38);
    ((VFnV)PTR(PTR(S2, 4), 0x30))(S2);

    S2 = PTR(self, 0x38);
    F32(self, 0x60) = F32(S2, 0x90);
    F32(self, 0x70) = F32(S2, 0x80);
    F32(self, 0x74) = F32(S2, 0x84);
    F32(self, 0x78) = F32(S2, 0x88);
    F32(self, 0x7C) = F32(S2, 0x8C);

    P = PHYS(self);
    F32(self, 0x80) = fabs((F32(P, 0x40) * F32(P, 0x10) + F32(P, 0x44) * F32(P, 0x14)) + F32(P, 0x48) * F32(P, 0x18));
    F32(self, 0x80) = F32(self, 0x80) + fabs((F32(P, 0x40) * F32(P, 0x30) + F32(P, 0x44) * F32(P, 0x34)) + F32(P, 0x48) * F32(P, 0x38));
    F32(self, 0x84) = fabs((F32(P, 0x40) * F32(P, 0x20) + F32(P, 0x44) * F32(P, 0x24)) + F32(P, 0x48) * F32(P, 0x28));

    ((VFnV)VSLOT(self, 0x34))(self);
}
