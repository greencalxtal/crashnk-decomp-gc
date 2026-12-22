// REL unit .text 0x9BD94..0x9C5F4 (Kart physics): two methods of a kart
// sub-object (vtable lbl_1_data_FCD0 family). Offsets read from the retail
// disassembly (build/GCNE7D/main_rel/asm/auto/tu_09bd94.s).
//
// self+0x2C -> pointer to the kart body K (*(self+0x2C)); self+0x38 -> a state
// block whose +0xB5 byte selects between two tuning sets in the table that
// lbl_1_bss_3ECE4 points to (set 1 is mostly 0x240 further, but not for every value).
//
// Rodata constants (inlined as literals): 14BE8 = 0.0f, 14BEC = 0.015f,
// 14BF0 = 0.5, 14BF8 = 3.0, 14C00 = 1.0f, 14C04 = 0.001f, 14C08 = 2.0f,
// 14C0C = 0.005f, 14C10 = 0.1f, 14C14 = 3.0f.
//
// Retail also leaves unset float registers around the fn_1_8B78C calls; those
// are not reproduced.

#include "fake_tgmath.h"

typedef unsigned char u8;
typedef signed char s8;
typedef float f32;
typedef unsigned int u32;

#define F32(p, off) (*(f32*)((u8*)(p) + (off)))
#define U8(p, off) (*(u8*)((u8*)(p) + (off)))
#define PTR(p, off) (*(void**)((u8*)(p) + (off)))

extern "C" {
extern u8* lbl_1_bss_3ECE4;
extern f32 lbl_1_bss_20F34;
extern s8 lbl_1_bss_20F38;
extern f32 lbl_1_bss_68C50[4];

f32 fn_1_9B798(void* self, void* a, void* b, void* c, f32 k);
void fn_1_8B78C(void* body, f32* v);
double fn_80082188(double); // acos wrapper
}

// Tuning value: set 0 at lo, set 1 at hi, picked by the state byte.
#define TUNE2(self, lo, hi) (U8(PTR(self, 0x38), 0xB5) == 0 ? F32(lbl_1_bss_3ECE4, lo) : F32(lbl_1_bss_3ECE4, hi))
#define TUNE(self, lo) TUNE2(self, lo, (lo) + 0x240)

// Virtual call helpers: slot offset in the vtable at *self.
#define VSLOT(self, off) (*(void***)(self))[(off) / 4]

struct Vec4 {
    f32 x, y, z, w;
} __attribute__((aligned(16)));

static __inline void scale(Vec4& v, f32 s) {
    v.x *= s;
    v.y *= s;
    v.z *= s;
}

// Retail calls this out of line from fn_1_9BF4C.
#pragma dont_inline on
extern "C" void fn_1_9BD94(void* self) {
    void* st = PTR(self, 0x38);
    if (*(u32*)((u8*)st + 0xB0) == 0) {
        return;
    }
    void* k = PTR(PTR(self, 0x2C), 0);
    f32 s = fn_1_9B798(self, (u8*)k + 0x10, (u8*)k + 0x30, (u8*)self + 0x70, 0.015f);
    st = PTR(self, 0x38);
    f32 scale = s * (U8(st, 0x44) ? TUNE(self, 0xAC) : TUNE(self, 0xA8));
    k = PTR(PTR(self, 0x2C), 0);
    f32 ax = F32(k, 0x70), ay = F32(k, 0x74), az = F32(k, 0x78);
    f32 nx = F32(k, 0x20), ny = F32(k, 0x24), nz = F32(k, 0x28);
    f32 d = ax * nx + ay * ny + az * nz;
    f32 v[4];
    v[0] = ax - nx * d + nx * scale;
    v[1] = ay - ny * d + ny * scale;
    v[2] = az - nz * d + nz * scale;
    v[3] = F32(k, 0x7C);
    fn_1_8B78C(k, v);
}
#pragma dont_inline reset

extern "C" void fn_1_9BF4C(void* self) {
    f32 v[4];
    void* k;
    f32 t;

    v[0] = lbl_1_bss_68C50[0];
    v[1] = lbl_1_bss_68C50[1];
    v[2] = lbl_1_bss_68C50[2];
    v[3] = lbl_1_bss_68C50[3];
    fn_1_8B78C(PTR(PTR(self, 0x2C), 0), v);

    ((void (*)(void*, f32))VSLOT(self, 0x40))(self, 2.0f * TUNE(self, 0x94));

    // Remove the component of the direction at +0x70 along K's normal (+0x20).
    k = PTR(PTR(self, 0x2C), 0);
    Vec4 n = *(Vec4*)((u8*)k + 0x20);
    scale(n, F32(self, 0x70) * n.x + F32(self, 0x74) * n.y + F32(self, 0x78) * n.z);
    F32(self, 0x70) -= n.x;
    F32(self, 0x74) -= n.y;
    F32(self, 0x78) -= n.z;

    f32 len2 = F32(self, 0x70) * F32(self, 0x70) + F32(self, 0x74) * F32(self, 0x74) +
               F32(self, 0x78) * F32(self, 0x78);
    if (len2 < 0.001f) {
        // degenerate: fall back to K's own direction (+0x10..+0x1C)
        k = PTR(PTR(self, 0x2C), 0);
        F32(self, 0x70) = F32(k, 0x10);
        F32(self, 0x74) = F32(k, 0x14);
        F32(self, 0x78) = F32(k, 0x18);
        F32(self, 0x7C) = F32(k, 0x1C);
    } else {
        len2 = sqrtf(len2);
        if (len2 != 0.0f) {
            f32 inv = 1.0f / len2;
            F32(self, 0x70) *= inv;
            F32(self, 0x74) *= inv;
            F32(self, 0x78) *= inv;
        }
    }

    if (lbl_1_bss_20F38 == 0) {
        lbl_1_bss_20F38 = 1;
        lbl_1_bss_20F34 = 0.005f;
    }
    f32 gate = U8(self, 0x48) ? lbl_1_bss_20F34 : 0.1f;
    if (gate != 0.0f) {
        ((void (*)(void*, void*, f32))VSLOT(self, 0x3C))(self, (u8*)self + 0x50, gate);
    }

    f32 speed = F32(self, 0x44);
    if (U8(self, 0x48)) {
        f32 a = speed < 3.0f ? TUNE(self, 0xA4) : TUNE(self, 0xA0);
        ((void (*)(void*, f32, f32))VSLOT(self, 0x38))(self, 0.0f, a);
    } else {
        f32 a = speed < 3.0f ? TUNE(self, 0x9C) : TUNE(self, 0x98);
        ((void (*)(void*, f32, f32))VSLOT(self, 0x38))(self, a, 0.0f);
    }

    ((void (*)(void*, f32))VSLOT(self, 0x44))(self, TUNE2(self, 0xCC, 0x2F0));

    k = PTR(PTR(self, 0x2C), 0);
    f32 dot = F32(k, 0x10) * F32(k, 0x50) + F32(k, 0x14) * F32(k, 0x54) + F32(k, 0x18) * F32(k, 0x58);
    if ((f32)fn_80082188(dot) > 1.0f) {
        ((void (*)(void*, f32, f32))VSLOT(self, 0x48))(self, TUNE2(self, 0xD8, 0x2FC), TUNE2(self, 0xDC, 0x300));
    } else {
        ((void (*)(void*, f32, f32))VSLOT(self, 0x48))(self, TUNE2(self, 0xD0, 0x2F4), TUNE2(self, 0xD4, 0x2F8));
    }

    fn_1_9BD94(self);

    // Clamp the impulse to the remaining budget (+0x60 - +0x80) and add it
    // along K's direction (+0x10) to the velocity at (K+0x94)+0x80.
    void* st = PTR(self, 0x38);
    k = PTR(PTR(self, 0x2C), 0);
    t = F32(self, 0x3C);
    f32 imp = U8(st, 0x44) ? t * TUNE2(self, 0x8C, 0x2D0) : t * TUNE2(self, 0x88, 0x2CC);
    f32 room = F32(self, 0x60) - F32(self, 0x80);
    imp = imp < room ? imp : room;
    if (imp > 0.0f) {
        void* b = PTR(k, 0x94);
        f32 m = (imp / t) * F32(b, 0x1B0);
        Vec4 dir = *(Vec4*)((u8*)k + 0x10);
        scale(dir, m);
        F32(b, 0x80) += dir.x;
        F32(b, 0x84) += dir.y;
        F32(b, 0x88) += dir.z;
    }
}
