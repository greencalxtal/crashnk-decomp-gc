// REL unit .text 0x111718..0x112544 (hot census function, HUD speedometer):
// the per-frame update of one HUD gauge element: a 7-state machine
// (0 idle/drain, 1 build the transform from the camera matrix, 2 hand over to
// the widget, 3/5 animate the bar while the slide-in/out timers run, 4 wait
// for the transition, 6 reset) that drives the two widgets at self+8/+0xC and
// +0x10 through the fn_1_6Cxxx calls and the vvMath matrix helpers.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md):
// - fn_1_111718: same calls, vtable slot, field offsets, state transitions
//   and float updates as retail; mwcc schedules the matrix temporaries and
//   the float compares differently.
//
// Every call argument count and every field offset below was read from the
// retail disassembly (build/GCNE7D/main_rel/asm/auto/tu_110ac8.s).

#include "fake_tgmath.h"

typedef unsigned char u8;
typedef signed short s16;
typedef unsigned int u32;
typedef signed long long s64;
typedef signed int s32;
typedef float f32;

#define U8(p, off) (*(u8*)((u8*)(p) + (off)))
#define S32(p, off) (*(s32*)((u8*)(p) + (off)))
#define F32(p, off) (*(f32*)((u8*)(p) + (off)))
#define PTR(p, off) (*(void**)((u8*)(p) + (off)))
#define VT(p) (*(void***)(p))

// engine globals
extern "C" void* lbl_1_bss_28B0;
extern "C" void* lbl_1_bss_12C5C;
extern "C" void* lbl_1_bss_4604;
extern "C" void* lbl_1_bss_7178;
extern "C" void* lbl_1_bss_4AD4;
extern "C" void* lbl_1_bss_1ED2C;
extern "C" void* lbl_1_bss_43CDC;
extern "C" void* lbl_1_bss_60E68;
extern "C" void* lbl_1_bss_84C0;
extern "C" f32 lbl_1_rodata_15FA8;
extern "C" f32 lbl_1_rodata_15FB8;
extern "C" f32 lbl_1_rodata_15FE0;
extern "C" f32 lbl_1_rodata_15FE8;
extern "C" f32 lbl_1_rodata_15FEC;

extern "C" void fn_1_4EDE8(void*);
extern "C" void* fn_1_4EDC8(void*, s32);
extern "C" void fn_1_113214(void*);
extern "C" void fn_1_110FF0(void*);
extern "C" void* fn_1_10B98(void*, s32);
extern "C" void fn_1_1132D8(void*, void*, void*, void*);
extern "C" void fn_800A66FC(void*);
extern "C" void fn_1_59DE8(void*, void*);
extern "C" void fn_800AD8E4(void*, void*, void*);
extern "C" void fn_800AD880(void*, void*, void*);
extern "C" void fn_800A6E3C(void*, void*);
extern "C" void fn_800A6EFC(void*, void*);
extern "C" void* fn_1_59F14(void*);
extern "C" void* fn_1_13E8C(void*, s32);
extern "C" void fn_1_147A4(void*, s32);
extern "C" s32 fn_1_11351C(void*);
extern "C" void fn_1_11259C(void*);
extern "C" void fn_1_11312C(void*);
extern "C" void fn_80112E94(void*, void*);
extern "C" void fn_1_113090(void*);
extern "C" void fn_8011318C(void*, void*);
extern "C" void fn_1_6C43C(void*, s32);
extern "C" void fn_1_6C160(void*, s32, s32);
extern "C" void fn_800A72A0(void*, f32, f32, f32);
extern "C" void* fn_1_6C4B4(void*);
extern "C" void fn_800A67F4(void*, void*, void*);
extern "C" void fn_800A211C(void*, void*);
extern "C" void fn_1_110DB8(void*);
extern "C" void* fn_1_20900(void*, s32);
extern "C" void fn_1_110B20(void*, s32);
extern "C" void fn_1_112E50(void*);
extern "C" void fn_1_112544(void*, s32, u8);
extern "C" void fn_1_6C0D8(void*);
extern "C" s32 fn_1_7F828(void*);
extern "C" s32 fn_1_232BAC(void*, void*, void*, s32, s32);
extern "C" void fn_1_103814(void*);

static u8* frame() {
    return *(u8**)((u8*)lbl_1_bss_84C0 + 4);
}
static s32 frame_ticks() {
    return *(s32*)(frame() + 0xC);
}
static s32 frame_delta() {
    return *(s32*)(frame() + 8);
}

// shared animation timer block of states 3 and 5 (a macro so both copies
// stay in the function, as retail has them)
#define ANIM_TICK(self, t) do { \
    if (U8(self, 0xA4) != 0 && (t) >= S32(self, 0xA8)) { \
        U8(self, 0xA4) = 0; \
        if (S32(self, 4) == 5) { \
            U8(self, 0xA6) = 1; \
            S32(self, 0xA8) += S32(self, 0x50); \
        } \
    } \
    if (U8(self, 0xA6) != 0 && (t) >= S32(self, 0xA8)) { \
        U8(self, 0xA6) = 0; \
        fn_1_11312C(self); \
        if (U8(self, 0xA5) == 0) { \
            fn_80112E94(PTR(self, 8), *(void**)PTR(self, 0x10)); \
        } \
    } \
    if (U8(self, 0xA5) != 0) { \
        if ((t) >= S32(self, 0xAC)) { \
            fn_1_113090(self); \
            if (S32(self, 4) == 5 && (U8(self, 0xA4) != 0 || U8(self, 0xA6) != 0)) { \
                fn_8011318C(PTR(self, 8), *(void**)PTR(self, 0x10)); \
                fn_1_6C43C(PTR(self, 0x10), 1); \
            } \
        } else { \
            f32 m[16]; \
            fn_800A66FC(m); \
            fn_800A72A0(m, lbl_1_rodata_15FA8, lbl_1_rodata_15FA8, F32(self, 0x54) * (f32)frame_delta()); \
            void* tr = fn_1_6C4B4(PTR(self, 0xC)); \
            fn_800A67F4(tr, tr, m); \
            u8* o = *(u8**)PTR(self, 0xC); \
            f32 out[12]; \
            fn_800A6EFC((u8*)o + 0x64, out); \
            u8* dst = *(u8**)PTR(o, 0x10C); \
            F32(dst, 8) = out[0]; \
            F32(dst, 0xC) = out[1]; \
            F32(dst, 0x10) = out[2]; \
            F32(dst, 0x14) = F32(o, 0x114); \
            fn_800A211C(PTR(o, 0x110), PTR(o, 0x10C)); \
        } \
    } \
} while (0)

extern "C" void fn_1_111718(void* self) {
    if (!(PTR(lbl_1_bss_28B0, 0x180) == 0 && PTR(lbl_1_bss_28B0, 0x184) == 0)) {
        return;
    }
    switch (S32(self, 4)) {
    case 1: {
        fn_1_4EDE8(lbl_1_bss_12C5C);
        void* holder = fn_1_4EDC8(lbl_1_bss_12C5C, 0);
        if (!(F32(PTR(holder, 8), 0x6C) < lbl_1_rodata_15FE8)) {
            goto end;
        }
        if (U8(self, 0xD4) == 0) {
            fn_1_113214(self);
            S32(self, 4) = 4;
            goto end;
        }
        fn_1_110FF0(self);
        void* w = fn_1_10B98(lbl_1_bss_4604, 0);
        fn_1_1132D8(self, w, (u8*)self + 0x70, (u8*)self + 0x88);
        F32(self, 0x7C) = F32(self, 0x2C);
        F32(self, 0x80) = F32(self, 0x30);
        F32(self, 0x84) = F32(self, 0x34);
        F32(self, 0x94) = F32(self, 0x38);
        F32(self, 0x98) = F32(self, 0x3C);
        F32(self, 0x9C) = F32(self, 0x40);
        if (holder != 0) {
            f32 m[16];
            fn_800A66FC(m);
            fn_1_59DE8(holder, m);
            fn_800AD8E4((u8*)self + 0x7C, (u8*)self + 0x7C, m);
            fn_800AD880((u8*)self + 0x94, (u8*)self + 0x94, m);
        }
        f32 m[16];
        fn_800A66FC(m);
        fn_1_59DE8(holder, m);
        f32 q[16];
        fn_800A6E3C(q, m);
        f32 tr[12];
        fn_800A6EFC(m, tr);
        f32 s0 = lbl_1_rodata_15FB8 /
                 sqrtf(m[0] * m[0] + m[1] * m[1] + m[2] * m[2]);
        f32 s1 = lbl_1_rodata_15FB8 /
                 sqrtf(m[4] * m[4] + m[5] * m[5] + m[6] * m[6]);
        f32 s2 = lbl_1_rodata_15FB8 /
                 sqrtf(m[8] * m[8] + m[9] * m[9] + m[10] * m[10]);
        f32 rx = m[8] * s2;
        f32 ry = m[9] * s2;
        f32 rz = m[10] * s2;
        f32 k = lbl_1_rodata_15FEC;
        f32 v100[4];
        v100[0] = rx * k + tr[0];
        v100[1] = ry * k + tr[1];
        v100[2] = rz * k + tr[2];
        v100[3] = lbl_1_rodata_15FB8;
        f32 v110[4];
        v110[0] = tr[0];
        v110[1] = tr[1];
        v110[2] = tr[2];
        v110[3] = lbl_1_rodata_15FB8;
        f32 f31;
        if (fn_1_232BAC(PTR(lbl_1_bss_60E68, 0x74), v110, v100, 0, 0)) {
            f31 = F32(PTR(lbl_1_bss_60E68, 0x74), 0x50);
        } else {
            f31 = 0.0f;
        }
        void* p = fn_1_59F14(holder);
        F32(self, 0x7C) += F32(p, 0x20) * f31;
        F32(self, 0x80) += F32(p, 0x24) * f31;
        F32(self, 0x84) += F32(p, 0x28) * f31;
        S32(self, 0x6C) = frame_ticks();
        fn_1_147A4(fn_1_13E8C(lbl_1_bss_4AD4, 0), 9);
        S32(self, 4) = 2;
    }
        // fall through
    case 2:
        if (!fn_1_11351C(self)) {
            goto end;
        }
        fn_1_11259C(self);
        S32(self, 4) = 3;
        goto end;
    case 3: {
        if (!(U8(self, 0xA4) != 0 || U8(self, 0xA5) != 0 ||
              (S32(self, 4) == 5 && U8(self, 0xA6) != 0))) {
            fn_1_113214(self);
            S32(self, 4) = 4;
            goto end;
        }
        ANIM_TICK(self, frame_ticks());
        fn_1_6C160(PTR(self, 0xC), 0, 0);
        goto end;
    }
    case 4: {
        s32 t = frame_ticks();
        fn_1_110DB8(self);
        if (PTR(self, 0x68) == 0 && t - S32(self, 0xA0) > 0x1388) {
            goto l1203c;
        }
        if (PTR(self, 0x68) != 0) {
            s32 v = S32(PTR(PTR(self, 0x68), 0x28), 0x18);
            if (!(v & 1) && !((v >> 1) & 1)) {
                goto l1203c;
            }
        }
        goto l12070;
    l1203c:
        if (U8(self, 0xD4) != 0) {
            S32(self, 4) = 5;
            fn_1_112E50(self);
        } else {
            fn_1_110B20(self, 0);
            S32(self, 4) = 0;
        }
    l12070:
        if (U8(self, 0xB0) != 0) {
            void* r = fn_1_20900(lbl_1_bss_7178, 0);
            if (r != 0) {
                s64 ret = ((s64(*)(void*, s32))VT(r)[0x34 / 4])(r, 0xF);
                if ((s32)ret > 0 && S32(self, 0x5C) != 5 && S32(self, 4) == 4) {
                    if (PTR(self, 0x68) == 0 ||
                        ((S32(PTR(PTR(self, 0x68), 0x28), 0x18) >> 2) & 1)) {
                        if (U8(self, 0xD4) != 0) {
                            S32(self, 4) = 5;
                            fn_1_112E50(self);
                        } else {
                            fn_1_110B20(self, 0);
                            S32(self, 4) = 0;
                        }
                        fn_1_103814(lbl_1_bss_43CDC);
                    }
                }
            }
        }
        if (S32(self, 4) == 0) {
            goto l12438;
        }
        goto end;
    }
    case 5: {
        fn_1_103814(lbl_1_bss_43CDC);
        if (U8(self, 0xA4) != 0 || U8(self, 0xA5) != 0 ||
            (S32(self, 4) == 5 && U8(self, 0xA6) != 0)) {
            fn_1_6C160(PTR(self, 0xC), 0, 0);
            ANIM_TICK(self, frame_ticks());
            goto end;
        }
        f32 a0 = F32(self, 0x70);
        f32 a1 = F32(self, 0x74);
        f32 a2 = F32(self, 0x78);
        f32 b0 = F32(self, 0x88);
        f32 b1 = F32(self, 0x8C);
        f32 b2 = F32(self, 0x90);
        F32(self, 0x70) = F32(self, 0x7C);
        F32(self, 0x74) = F32(self, 0x80);
        F32(self, 0x78) = F32(self, 0x84);
        F32(self, 0x88) = F32(self, 0x94);
        F32(self, 0x8C) = F32(self, 0x98);
        F32(self, 0x90) = F32(self, 0x9C);
        F32(self, 0x7C) = a0;
        F32(self, 0x80) = a1;
        F32(self, 0x84) = a2;
        F32(self, 0x94) = b0;
        F32(self, 0x98) = b1;
        F32(self, 0x9C) = b2;

        S32(self, 0x6C) = frame_ticks();
        S32(self, 4) = 6;
        goto end;
    }
    case 6:
        if (!fn_1_11351C(self)) {
            goto end;
        }
        fn_1_147A4(fn_1_13E8C(lbl_1_bss_4AD4, 0), 1);
        fn_1_110B20(self, 0);
        S32(self, 4) = 0;
        goto end;
    case 0:
    l12438:
        if (S32(self, 0xD0) > 0 && !fn_1_7F828(lbl_1_bss_1ED2C)) {
            fn_1_112544(self, S32(self, 0xB4), U8(self, 0xC8));
            s32 i = 1;
            s32 j = 4;
            while (i < S32(self, 0xD0)) {
                S32((u8*)self + j, 0xB0) = S32((u8*)self + j, 0xB4);
                U8((u8*)self + i, 0xC7) = U8((u8*)self + i, 0xC8);
                i++;
                j += 4;
            }
            S32(self, 0xD0) -= 1;
        }
        goto end;
    default:
        break;
    }
end:
    if (PTR(self, 0xC) != 0 && PTR(self, 0x10) != 0) {
        fn_1_6C0D8(PTR(self, 0xC));
        fn_1_6C160(PTR(self, 0x10), 0, 0);
        fn_1_6C0D8(PTR(self, 0x10));
    }
}
