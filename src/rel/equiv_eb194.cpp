// REL unit .text 0xEB194..0xEB5AC (hot census function, HUD): per-frame
// update of one HUD widget driver: looks the widget up in the scene object
// list, creates/reconfigures the +0xE4 widget through fn_1_68E30, drives its
// scale by the frame delta, and tears it down once the scale passes the
// widget length.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md):
// - fn_1_EB194: same calls, field offsets and float updates as retail; mwcc
//   schedules the scale temporaries and the teardown compare differently.
//
// Every call argument count and every field offset below was read from the
// retail disassembly (build/GCNE7D/main_rel/asm/auto/tu_0ea9ac.s).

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

extern "C" void* lbl_1_bss_84C0;
extern "C" void* lbl_1_bss_1ED2C;
extern "C" void* lbl_1_bss_16CB0;
extern "C" void* lbl_1_bss_43CDC;
extern "C" u8 lbl_1_bss_3BFC1[];
extern "C" u8 lbl_1_data_13608[];
extern "C" const f32 lbl_1_rodata_159C8;
extern "C" const f32 lbl_1_rodata_159CC;
extern "C" const f32 lbl_1_rodata_159D4;
extern "C" const f32 lbl_1_rodata_159E8;

extern "C" u8 fn_1_EC614(void*, void*);
extern "C" void* fn_1_813A4(void*);
extern "C" s32 fn_8003D81C(void*, void*);
extern "C" void* fn_1_68E30(void*, void*, s32);
extern "C" void fn_800AAE38(void*, f32, f32, f32);
extern "C" void fn_1_6C3A8(void*, void*);
extern "C" void fn_80112E94(void*, void*);
extern "C" void fn_1_EC244(void*, void*);
extern "C" void fn_1_6C33C(void*, void*);
extern "C" f32* fn_1_6C4B4(void*);
extern "C" void fn_800A6EFC(void*, void*);
extern "C" void fn_1_6C0D8(void*);
extern "C" void fn_8011318C(void*, void*);
extern "C" void fn_1_69010(void*, void*);
extern "C" void fn_1_1031B8(void*, void*, f32, f32, s32, s32, s32);

static u8* frame() {
    return *(u8**)((u8*)lbl_1_bss_84C0 + 4);
}

extern "C" void fn_1_EB194(void* self) {
    u8* g = (u8*)lbl_1_bss_1ED2C;
    f32 f30 = (f32)(*(s32*)(frame() + 8)) / lbl_1_rodata_159E8;
    f32 f31 = F32(self, 0x120);
    if (S32(g, 0x198) > 0) {
        void* h = PTR(g, 0x188);
        if (fn_1_EC614(self, h) && PTR(self, 0xE4) == 0) {
            void* key = fn_1_813A4(h);
            u8* mgr = (u8*)PTR(lbl_1_bss_1ED2C, 0x34);
            u8* found = 0;
            for (s32 i = 0; i < S32(mgr, 0x14); i++) {
                if (fn_8003D81C(PTR(PTR(mgr, 0x10), i * 8), key) == 0) {
                    found = (u8*)PTR(mgr, 0x10) + i * 8;
                    break;
                }
            }
            u8* base = (u8*)PTR(PTR(lbl_1_bss_1ED2C, 0x34), 0x10);
            s32 slot = found ? (found - (u8*)PTR(mgr, 0x10)) / 8 : -1;
            void* w = fn_1_68E30(lbl_1_bss_16CB0,
                                 PTR(base + slot * 8, 4), 1);
            PTR(self, 0xE4) = w;
            U8(PTR(PTR(self, 0xE4), 0), 0x108) = 1;
            U8(PTR(PTR(self, 0xE4), 0), 0x60) = 0;
            f32 sp[4];
            fn_800AAE38(sp, lbl_1_rodata_159C8, lbl_1_rodata_159CC,
                        lbl_1_rodata_159CC);
            fn_1_6C3A8(PTR(self, 0xE4), sp);
            fn_80112E94(PTR(self, 0x5C), *(void**)PTR(self, 0xE4));
        }
        if (PTR(self, 0xE4) != 0) {
            f32 p[3];
            fn_1_EC244(self, p);
            fn_1_6C33C(PTR(self, 0xE4), p);
        }
        U8(lbl_1_bss_3BFC1, 0) = 1;
        goto l574;
    }
    if (PTR(self, 0xE4) == 0) {
        goto l574;
    }
    U8(lbl_1_bss_3BFC1, 0) = 1;
    switch (S32(self, 0xE8)) {
    case 0:
        S32(g, 0x19C) = 2;
        break;
    case 1:
        S32(g, 0x19C) = 1;
        break;
    case 2:
        S32(g, 0x19C) = 3;
        break;
    default:
        break;
    }
    {
        f32 v[3];
        fn_800A6EFC(fn_1_6C4B4(PTR(self, 0xE4)), v);
        f32 len = sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
        f32 k = lbl_1_rodata_159D4 / len;
        f32 scale = f30 * f31;
        f32 nx = v[0] * k;
        f32 ny = v[1] * k;
        f32 nz = v[2] * k;
        if (scale >= len) {
            S32(lbl_1_bss_1ED2C, 0x19C) = 0;
            fn_8011318C(PTR(self, 0x5C), *(void**)PTR(self, 0xE4));
            fn_1_69010(lbl_1_bss_16CB0, PTR(self, 0xE4));
            fn_1_1031B8(lbl_1_bss_43CDC, lbl_1_data_13608,
                        lbl_1_rodata_159CC, lbl_1_rodata_159D4, 0, 0, 0);
            PTR(self, 0xE4) = 0;
            U8(lbl_1_bss_3BFC1, 0) = 0;
        } else {
            nx *= scale;
            ny *= scale;
            nz *= scale;
            v[0] -= nx;
            v[1] -= ny;
            v[2] -= nz;
            f32 out[3];
            out[0] = v[0];
            out[1] = v[1];
            out[2] = v[2];
            fn_1_6C33C(PTR(self, 0xE4), out);
        }
    }
l574:
    if (PTR(self, 0xE4) != 0) {
        fn_1_6C0D8(PTR(self, 0xE4));
    }
}
