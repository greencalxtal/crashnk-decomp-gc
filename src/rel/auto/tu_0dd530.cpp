// main_rel unit .text 0xDD530-0xDDA30 (weapons, items, power-ups): update of a
// projectile/pickup against the kart it has reached (self+0xD0): blocked,
// absorbed or applied according to the kart's effect bits.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#include "include/fake_tgmath.h"

typedef unsigned char u8;
typedef int s32;
typedef unsigned int u32;
typedef float f32;

#define PTRAT(p, off) (*(void**)((u8*)(p) + (off)))
#define S32AT(p, off) (*(s32*)((u8*)(p) + (off)))
#define U32AT(p, off) (*(u32*)((u8*)(p) + (off)))
#define F32AT(p, off) (*(f32*)((u8*)(p) + (off)))
#define U8AT(p, off) (*(u8*)((u8*)(p) + (off)))

extern "C" {

extern void* lbl_1_bss_3ECE4;

u8 fn_1_C15BC(void* effects, s32 bit);
void fn_1_C1604(void* effects, s32 id, s32 v);
void fn_1_C1530(void* effects, s32 a, s32 b);
void fn_1_DE72C(void* self);
void fn_1_8C68C(void* obj, s32 a, s32 b);
void fn_1_27E48(void* obj, s32 a);
s32 fn_1_55988(void* kart, s32 kind, void* other);

}  // extern "C"

#define VCALL(obj, off, type) ((type)PTRAT(PTRAT(obj, 0x4), off))

typedef void (*VFn34)(void*, s32);
typedef u8 (*VFn30)(void*);
typedef void (*VFn2C)(void*, void*, s32, s32);

static inline void* effects(void* self) { return PTRAT(PTRAT(self, 0xD0), 0x88); }

static inline void stop(void* self) {
    VCALL(self, 0x34, VFn34)(self, 0);
    fn_1_DE72C(self);
}

// Effect bit of this kind of projectile.
static inline s32 kindBit(void* self) {
    if (U8AT(self, 0xE8) != 0) {
        return 0xC;
    }
    if (U8AT(self, 0xE9) != 0) {
        return 0xD;
    }
    return 6;
}

extern "C" s32 fn_1_DD530(void* self) {
    void* kart = PTRAT(self, 0xD0);
    if ((kart != 0 && kart != PTRAT(self, 0xEC)) || S32AT(self, 0x84) == 0) {
        if (S32AT(self, 0x84) != 0) {
            S32AT(self, 0x84) = 0;
        }
        if (PTRAT(self, 0xD0) != 0) {
            S32AT(self, 0x88) = 0;
            if (fn_1_C15BC(effects(self), 0) != 0) {
                stop(self);
                fn_1_C1604(effects(self), 0, 0);
                fn_1_C1530(effects(self), 0x13, 0);
                S32AT(self, 0xE4) = 3;
                return 1;
            }
            if (fn_1_C15BC(effects(self), 2) != 0 || fn_1_C15BC(effects(self), 0x13) != 0) {
                stop(self);
                S32AT(self, 0xE4) = 3;
                return 1;
            }
            if (fn_1_C15BC(effects(self), kindBit(self)) != 0) {
                if (U8AT(self, 0xE8) != 0) {
                    fn_1_8C68C(PTRAT(PTRAT(self, 0xD0), 0x78), 7, 0);
                    stop(self);
                    S32AT(self, 0xE4) = 3;
                    fn_1_C1604(effects(self), kindBit(self), 0);
                    fn_1_27E48((u8*)self + 0x10, 9);
                } else {
                    stop(self);
                    S32AT(self, 0xE4) = 3;
                    fn_1_C1604(effects(self), kindBit(self), 0);
                }
                return 1;
            }
            if (fn_1_C15BC(effects(self), 0xA) != 0) {
                stop(self);
                S32AT(self, 0xE4) = 3;
                fn_1_C1604(effects(self), 0xA, 0);
                VCALL(PTRAT(self, 0xD0), 0x2C, VFn2C)(PTRAT(self, 0xD0), PTRAT(self, 0xEC), 1, 0);
            } else if (fn_1_C15BC(effects(self), 0xB) != 0) {
                stop(self);
                S32AT(self, 0xE4) = 3;
                fn_1_C1604(effects(self), 0xB, 0);
                VCALL(PTRAT(self, 0xD0), 0x2C, VFn2C)(PTRAT(self, 0xD0), PTRAT(self, 0xEC), 1, 0);
            } else if (U8AT(self, 0xEA) != 0) {
                fn_1_C1530(effects(self), 0xF, 0);
                fn_1_55988(PTRAT(self, 0xD0), 3, PTRAT(self, 0xEC));
                S32AT(self, 0xE4) = 3;
                U8AT(self, 0xC) = 1;
                return 1;
            } else if (U8AT(self, 0xEB) != 0) {
                fn_1_C1530(effects(self), 0x12, 0);
                fn_1_55988(PTRAT(self, 0xD0), 6, PTRAT(self, 0xEC));
                fn_1_27E48((u8*)self + 0x10, 8);
                S32AT(self, 0xE4) = 3;
                U8AT(self, 0xC) = 1;
                return 1;
            } else {
                if (U8AT(self, 0xE8) != 0) {
                    fn_1_27E48((u8*)self + 0x10, 9);
                } else if (U8AT(self, 0xE9) != 0) {
                    fn_1_27E48((u8*)self + 0x10, 0xA);
                } else {
                    fn_1_27E48((u8*)self + 0x10, 0xD);
                }
                S32AT(self, 0xD4) = S32AT(PTRAT(lbl_1_bss_3ECE4, 0), 0x124);
                if (U8AT(self, 0xE9) != 0) {
                    S32AT(self, 0xD4) = S32AT(PTRAT(lbl_1_bss_3ECE4, 0), 0x24C);
                }
                U8AT(self, 0x8C) = 0;
                U8AT(self, 0xC) = 1;
                fn_1_C1530(effects(self), kindBit(self), 0);
                S32AT(self, 0xE4) = 1;
                S32AT(self, 0xE0) = -1000;
                U8AT(self, 0xC) = 1;
            }
        }
    }
    return VCALL(self, 0x30, VFn30)(self) == 0;
}
