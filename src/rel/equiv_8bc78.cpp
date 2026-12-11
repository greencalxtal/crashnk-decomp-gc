// REL unit .text 0x8BC78..0x8C68C (hot census function, Kart physics): the
// per-frame kart physics update: surface normal / penetration correction
// against the collision object, suspension and velocity integration, drift
// and gravity timers, the per-state tick dispatched through the member
// function pointer table, and the ground-plane snap that follows.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md):
// - fn_1_8BC78: same calls, field offsets and float updates as retail; mwcc
//   schedules the vector temporaries and the fused multiply-adds differently.
//
// Every call argument count and every field offset below was read from the
// retail disassembly (build/GCNE7D/main_rel/asm/auto/tu_08afa0.s).

#include "fake_tgmath.h"

typedef unsigned char u8;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

#define U8(p, off) (*(u8*)((u8*)(p) + (off)))
#define S32(p, off) (*(s32*)((u8*)(p) + (off)))
#define F32(p, off) (*(f32*)((u8*)(p) + (off)))
#define PTR(p, off) (*(void**)((u8*)(p) + (off)))

// engine globals
extern "C" f32 lbl_1_bss_68C50[4];
extern "C" u8 lbl_1_bss_2025C[];
extern "C" void* lbl_1_bss_60E68;
extern "C" void* lbl_1_bss_4A10C;
extern "C" f32 lbl_1_rodata_14AD0;
extern "C" f32 lbl_1_rodata_14AD4;
extern "C" f32 lbl_1_rodata_14AF8;
extern "C" f32 lbl_1_rodata_14B00;
extern "C" f32 lbl_1_rodata_14B04;
extern "C" f32 lbl_1_rodata_14B08;

extern "C" void fn_1_2E9D8(void*, void*);
extern "C" void fn_1_37C78(void*, void*);
extern "C" void fn_1_8B78C(void*, void*);
extern "C" void fn_1_8CA08(void*);
extern "C" void fn_1_8D224(void*);
extern "C" s32 fn_1_232BAC(void*, void*, void*, s32, s32);
extern "C" void fn_1_8C9C8(void*, s32, s32);
extern "C" void fn_1_8D698(void*, f32);
extern "C" void fn_1_8D960(void*, f32);
extern "C" void fn_1_8DD48(void*, f32);
extern "C" void fn_1_8DE90(void*, f32);
extern "C" s32 fn_8005A5AC(void*, void*);
extern "C" void fn_1_197278(void*, s32, void*, void*);
extern "C" void fn_1_92BC4(void*, void*, f32, f32);
extern "C" void fn_1_931CC(void*, f32);
extern "C" void fn_1_91AD4(void*, f32);
extern "C" s32 __ptmf_test(void*);

// The state tick is a member function pointer at lbl_1_bss_2025C + state*0x24
// + 0xC; a real member pointer call reproduces the __ptmf_test/__ptmf_scall
// sequence retail uses.
struct Kart {
    virtual void tick(f32 dt);
};
typedef void (Kart::*TickFn)(f32);

extern "C" void fn_1_8BC78(void* self, f32 dt) {
    if (PTR(self, 0x38) == 0 && PTR(self, 0x3C) == 0) {
        return;
    }
    f32 vx = F32(self, 0x3B0);
    f32 vy = F32(self, 0x3B4);
    f32 vz = F32(self, 0x3B8);
    f32 len2 = vx * vx + vy * vy + vz * vz;
    if (len2 > 0.0f) {
        f32 len = sqrtf(len2);
        if (len != 0.0f) {
            f32 s = lbl_1_rodata_14AF8 / len;
            vx *= s;
            vy *= s;
            vz *= s;
        } else {
            len = 0.0f;
        }
        u8* body = *(u8**)PTR(self, 0x2C);
        body = *(u8**)body;
        f32 dx = F32(body, 0x40) - F32(self, 0x3D0);
        f32 dy = F32(body, 0x44) - F32(self, 0x3D4);
        f32 dz = F32(body, 0x48) - F32(self, 0x3D8);
        f32 dot = vx * dx + vy * dy + vz * dz;
        if (dot > 0.0f) {
            if (dot >= len) {
                dot = len;
            }
            f32 t = dot / len;
            u8* body2 = *(u8**)PTR(self, 0x2C);
            body2 = *(u8**)body2;
            u8* col = *(u8**)PTR(body2, 0x94);
            f32 k = lbl_1_rodata_14AD4 * F32(col, 0x1B0) * t;
            f32 push[3];
            push[0] = F32(self, 0x3B0) * k;
            push[1] = F32(self, 0x3B4) * k;
            push[2] = F32(self, 0x3B8) * k;
            fn_1_2E9D8(col, push);
        }
        F32(self, 0x3B0) = lbl_1_bss_68C50[0];
        F32(self, 0x3B4) = lbl_1_bss_68C50[1];
        F32(self, 0x3B8) = lbl_1_bss_68C50[2];
        F32(self, 0x3BC) = lbl_1_bss_68C50[3];
        F32(self, 0x3D0) = lbl_1_bss_68C50[0];
        F32(self, 0x3D4) = lbl_1_bss_68C50[1];
        F32(self, 0x3D8) = lbl_1_bss_68C50[2];
        F32(self, 0x3DC) = lbl_1_bss_68C50[3];
    }
    F32(self, 0x3B0) += F32(self, 0x3C0);
    F32(self, 0x3B4) += F32(self, 0x3C4);
    F32(self, 0x3B8) += F32(self, 0x3C8);
    F32(self, 0x3C0) = lbl_1_bss_68C50[0];
    F32(self, 0x3C4) = lbl_1_bss_68C50[1];
    F32(self, 0x3C8) = lbl_1_bss_68C50[2];
    F32(self, 0x3CC) = lbl_1_bss_68C50[3];
    if (S32(self, 0x3E0) == 0xE) {
        fn_1_37C78(*(void**)PTR(self, 0x2C), lbl_1_bss_68C50);
        fn_1_8B78C(*(void**)PTR(self, 0x2C), lbl_1_bss_68C50);
        return;
    }
    fn_1_8CA08(self);
    U8(self, 0x504) = 0;
    fn_1_8D224(self);
    if (U8(self, 0x402)) {
        F32(self, 0x528) = lbl_1_rodata_14AD0;
    } else if (S32(self, 0x3E0) != 9 && S32(self, 0x3E0) != 1) {
        F32(self, 0x528) += dt;
        if (F32(self, 0x528) > lbl_1_rodata_14B00) {
            u8* body = *(u8**)PTR(self, 0x2C);
            body = *(u8**)body;
            f32 k = lbl_1_rodata_14B04;
            u8* col = *(u8**)PTR(body, 0x94);
            f32 va[4];
            va[0] = F32(col, 0x30);
            va[1] = F32(col, 0x34);
            va[2] = F32(col, 0x38);
            va[3] = F32(col, 0x3C);
            f32 vb[4];
            vb[0] = F32(body, 0x20) * k + F32(col, 0x30);
            vb[1] = F32(body, 0x24) * k + F32(col, 0x34);
            vb[2] = F32(body, 0x28) * k + F32(col, 0x38);
            vb[3] = F32(col, 0x3C);
            if (!fn_1_232BAC(PTR(lbl_1_bss_60E68, 0x74), va, vb, 0, 0)) {
                F32(self, 0x528) = lbl_1_rodata_14AD0;
                U8(self, 0x505) = 0;
                fn_1_8C9C8(self, 9, 0);
            }
        }
    }
    fn_1_8D698(self, dt);
    fn_1_8D960(self, dt);
    fn_1_8DD48(self, dt);
    fn_1_8DE90(self, dt);
    fn_1_8B78C(*(void**)PTR(self, 0x2C), lbl_1_bss_68C50);
    f32 ground[4];
    if (U8(self, 0x428) && S32(self, 0x464) != -1 && S32(self, 0x46C) != -1) {
        u8* list = *(u8**)PTR(PTR(self, 0xAC), 0x8);
        list = *(u8**)PTR(list, 0x10);
        u8* ent = *(u8**)(list + S32(self, 0x464) * 4);
        if (ent != 0 && !fn_8005A5AC(ent, lbl_1_bss_4A10C)) {
            ent = 0;
        }
        u8* body = *(u8**)PTR(self, 0x2C);
        body = *(u8**)body;
        f32 probe[4];
        probe[0] = F32(body, 0x30);
        probe[1] = F32(body, 0x34);
        probe[2] = F32(body, 0x38);
        probe[3] = F32(body, 0x3C);
        fn_1_197278(ent, S32(self, 0x46C), probe, ground);
        f32 c = lbl_1_rodata_14AD4;
        ground[0] = ground[0] * c;
        ground[1] = ground[1] * c;
        ground[2] = ground[2] * c;
        ground[3] = lbl_1_rodata_14AF8;
    } else {
        ground[0] = F32(self, 0x410);
        ground[1] = F32(self, 0x414);
        ground[2] = F32(self, 0x418);
        ground[3] = F32(self, 0x41C);
    }
    fn_1_92BC4(self, ground, lbl_1_rodata_14B08, dt);
    if (U8(self, 0x428)) {
        u8* body = *(u8**)PTR(self, 0x2C);
        body = *(u8**)body;
        f32 f4 = F32(body, 0x44);
        f32 f1 = f4 * F32(body, 0x14);
        f32 f3 = f4 * F32(body, 0x34);
        f32 f5 = F32(body, 0x40);
        f1 = f5 * F32(body, 0x10) + f1;
        f32 f6 = F32(body, 0x48);
        f3 = f5 * F32(body, 0x30) + f3;
        f1 = f6 * F32(body, 0x18) + f1;
        f32 f2 = f6 * F32(body, 0x38) + f3;
        f1 = f1 * f1;
        f4 = f2 * f2 + f1;
        if (f4 > 0.0f) {
            f4 = sqrtf(f4);
        }
        F32(self, 0x42C) = f4;
    } else {
        u8* body = *(u8**)PTR(self, 0x2C);
        body = *(u8**)body;
        f32 f2 = F32(body, 0x40);
        f32 f1 = F32(body, 0x44);
        f2 = f2 * f2;
        f1 = f1 * f1;
        f32 f4 = f2 + f1;
        if (f4 > 0.0f) {
            f4 = sqrtf(f4);
        }
        F32(self, 0x42C) = f4;
    }
    if (!(F32(self, 0x42C) > 0.0f)) {
        F32(self, 0x54C) += dt;
    } else if (F32(self, 0x3EC) > 0.0f) {
        F32(self, 0x54C) = lbl_1_rodata_14AD0;
    }
    {
        s32 state = S32(self, 0x3E0);
        u8* pmf = lbl_1_bss_2025C + state * 0x24 + 0xC;
        if (__ptmf_test(pmf) != 0) {
            TickFn fn = *(TickFn*)pmf;
            (((Kart*)self)->*fn)(dt);
        }
    }
    fn_1_931CC(self, dt);
    fn_1_91AD4(self, dt);
    {
        f32 x = F32(self, 0x3B0);
        f32 y = F32(self, 0x3B4);
        f32 z = F32(self, 0x3B8);
        if (x * x + y * y + z * z > 0.0f) {
            u8* body = *(u8**)PTR(self, 0x2C);
            body = *(u8**)body;
            F32(self, 0x3D0) = F32(body, 0x40);
            F32(self, 0x3D4) = F32(body, 0x44);
            F32(self, 0x3D8) = F32(body, 0x48);
            F32(self, 0x3DC) = F32(body, 0x4C);
            u8* col = *(u8**)PTR(body, 0x94);
            f32 s = lbl_1_rodata_14AF8 / F32(col, 0x1B0);
            f32 px = F32(col, 0x80) * s;
            f32 py = F32(col, 0x84) * s;
            f32 pz = F32(col, 0x88) * s;
            F32(self, 0x3D0) += dt * px;
            F32(self, 0x3D4) += dt * py;
            F32(self, 0x3D8) += dt * pz;
            f32 n[4];
            f32 scale = F32(col, 0x1B0);
            n[0] = F32(self, 0x3B0) * scale;
            n[1] = F32(self, 0x3B4) * scale;
            n[2] = F32(self, 0x3B8) * scale;
            n[3] = F32(self, 0x3BC);
            fn_1_2E9D8(col, n);
        }
    }
    U8(self, 0x402) = 0;
    F32(self, 0x434) -= dt;
    if (!(F32(self, 0x434) > 0.0f)) {
        F32(self, 0x438) = lbl_1_rodata_14AD0;
        F32(self, 0x440) = lbl_1_bss_68C50[0];
        F32(self, 0x444) = lbl_1_bss_68C50[1];
        F32(self, 0x448) = lbl_1_bss_68C50[2];
        F32(self, 0x44C) = lbl_1_bss_68C50[3];
        U8(self, 0x450) = 0;
        U8(self, 0x451) = 0;
        F32(self, 0x434) = lbl_1_rodata_14AD0;
    }
    F32(self, 0x454) -= dt;
    if (!(F32(self, 0x454) > 0.0f)) {
        U8(self, 0x458) = 0;
    }
    F32(self, 0x45C) += dt;
}
