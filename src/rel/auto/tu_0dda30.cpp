// main_rel unit .text 0xDDA30-0xDE11C

typedef unsigned char u8;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;

#define AT(T, p, off) (*(T*)((u8*)(p) + (off)))

struct Vec4 {
    f32 x, y, z, w;
} __attribute__((aligned(16)));

typedef void (*VFn34)(void*, s32);
typedef void (*VFn2C)(void*, void*, s32, s32);

#define VFN(obj, off, type) AT(type, AT(void*, obj, 0x4), off)

extern "C" {
extern void* lbl_1_bss_84C0;
extern void* lbl_1_bss_3ECE4;
extern s32 lbl_1_bss_37DF4;
extern f32 lbl_1_rodata_157B4;
extern f32 lbl_1_rodata_157B8;
extern f32 lbl_1_rodata_157C0;

u8 fn_1_C15BC(void* effects, s32 bit);
void fn_1_C1604(void* effects, s32 id, s32 v);
u8 fn_1_CFF2C(void* self);
void fn_1_D07F8(void* self, const Vec4* a, const Vec4* b, s32 count, f32 t);
s32 fn_1_DD530(void* self);
void fn_1_DE72C(void* self);
}

// Effect bit of this kind of projectile.
static inline s32 kindBit(void* self) {
    if (AT(u8, self, 0xE8) != 0) {
        return 0xC;
    }
    if (AT(u8, self, 0xE9) != 0) {
        return 0xD;
    }
    return 6;
}

static inline void* effects(void* self) { return AT(void*, AT(void*, self, 0xD0), 0x88); }

// Throws the item off along the kart's up vector and enters state 2.
static inline void throwOff(void* self) {
    char* body = AT(char*, AT(void*, AT(void*, AT(void*, self, 0xD0), 0x78), 0x2C), 0);
    const Vec4* up = (const Vec4*)(body + 0x20);
    f32 k = lbl_1_rodata_157B8;
    Vec4 target;
    target.x = up->x * k + AT(f32, self, 0x10);
    target.y = up->y * k + AT(f32, self, 0x14);
    target.z = up->z * k + AT(f32, self, 0x18);
    target.w = up->w;
    fn_1_D07F8(self, &target, up, 0x4B0, lbl_1_rodata_157C0);
    AT(s32, self, 0x80) = 0;
    AT(void*, self, 0xD0) = 0;
    AT(s32, self, 0xE4) = 2;
}

// Counts the kart's shakes; enough of them in time throw the item off.
extern "C" s32 fn_1_DDA30(void* self) {
    void* frame = AT(void*, lbl_1_bss_84C0, 0x4);
    s32 now = AT(s32, frame, 0xC);
    s32 dt = AT(s32, frame, 0x8);
    if (AT(s32, self, 0xE0) < 0) {
        AT(s32, self, 0xE0) += dt;
        if (AT(s32, self, 0xE0) > 0) {
            AT(s32, self, 0xE0) = 0;
        }
        return 0;
    }
    void* phys = AT(void*, AT(void*, self, 0xD0), 0x78);
    if (AT(s32, phys, 0x3E0) == 4 && AT(f32, phys, 0x490) > lbl_1_rodata_157B4) {
        if (AT(u8, self, 0xD8) == 0) {
            AT(s32, self, 0xDC) += 1;
            AT(u8, self, 0xD8) = 1;
            s32 count = AT(s32, self, 0xDC);
            if (count == 1) {
                AT(s32, self, 0xE0) = now;
            } else if (count > 1) {
                if (now - AT(s32, self, 0xE0) > 0xCE4) {
                    AT(s32, self, 0xE0) = now;
                    AT(s32, self, 0xDC) = 1;
                } else if (count > 4 || (AT(u8, self, 0xE8) != 0 && count > 2)) {
                    fn_1_C1604(effects(self), kindBit(self), 0);
                    throwOff(self);
                }
            }
        }
    } else {
        AT(u8, self, 0xD8) = 0;
    }
    return 0;
}

// State 1: the item rides on the kart at self+0xD0.
extern "C" s32 fn_1_DDC80(void* self) {
    AT(s32, self, 0x80) = 0x3E8;
    char* body = AT(char*, AT(void*, AT(void*, AT(void*, self, 0xD0), 0x78), 0x2C), 0);
    char* xform = AT(char*, body, 0x94);
    AT(f32, self, 0x10) = AT(f32, xform, 0x30);
    AT(f32, self, 0x14) = AT(f32, xform, 0x34);
    AT(f32, self, 0x18) = AT(f32, xform, 0x38);
    AT(f32, self, 0x60) = AT(f32, xform, 0x40);
    AT(f32, self, 0x70) = AT(f32, xform, 0x50);
    AT(f32, self, 0x74) = AT(f32, xform, 0x54);
    AT(f32, self, 0x78) = AT(f32, xform, 0x58);
    AT(f32, self, 0x7C) = AT(f32, xform, 0x5C);

    if (fn_1_C15BC(effects(self), kindBit(self)) == 0) {
        if (AT(u8, self, 0xE8) != 0) {
            throwOff(self);
            return 0;
        }
        if (AT(u8, self, 0xEA) == 0 && AT(u8, self, 0xE9) == 0) {
            void* kart = AT(void*, self, 0xD0);
            VFN(kart, 0x2C, VFn2C)(kart, AT(void*, self, 0xEC), 1, 0);
        }
        AT(s32, self, 0xD4) = 0;
        AT(s32, self, 0xE4) = 3;
        return 1;
    }
    if (AT(u8, self, 0xE8) == 0) {
        AT(s32, self, 0xD4) -= AT(s32, AT(void*, lbl_1_bss_84C0, 0x4), 0x8);
        if (AT(s32, self, 0xD4) <= 0) {
            fn_1_C1604(effects(self), kindBit(self), 0);
            if (AT(u8, self, 0xE9) == 0) {
                void* kart = AT(void*, self, 0xD0);
                VFN(kart, 0x2C, VFn2C)(kart, AT(void*, self, 0xEC), 1, 0);
                fn_1_DE72C(self);
            }
            AT(s32, self, 0xE4) = 3;
            return 1;
        }
    }
    fn_1_DDA30(self);
    return 0;
}

// Per-frame update; returns nonzero when the item is finished.
extern "C" s32 fn_1_DDF90(void* self) {
    if (fn_1_CFF2C(self) != 0) {
        return 1;
    }
    if (AT(s32, self, 0x88) < 0) {
        if (AT(u8, self, 0xE8) != 0) {
            AT(s32, self, 0x88) = AT(s32, lbl_1_bss_3ECE4, 0x1F4);
        } else if (AT(u8, self, 0xE9) != 0) {
            AT(s32, self, 0x88) = 0x7530;
        } else if (AT(u8, self, 0xEA) != 0) {
            AT(s32, self, 0x88) = 0x7530;
        } else if (AT(u8, self, 0xEB) != 0) {
            AT(s32, self, 0x88) = 0x7530;
        } else {
            AT(s32, self, 0x88) = AT(u32, self, 0xEC) != 0 ? 0x15F90 : 0x7FFFFFFF;
        }
    }
    if (AT(u8, self, 0xEB) != 0 && AT(s32, self, 0xF0) + 0x32 < lbl_1_bss_37DF4) {
        return 1;
    }
    switch (AT(s32, self, 0xE4)) {
    case 0:
        return fn_1_DD530(self);
    case 1:
        AT(u8, self, 0x24) = 0;
        return fn_1_DDC80(self);
    case 2:
        AT(u8, self, 0x24) = 0;
        if (AT(u8, self, 0x8C) != 0) {
            return 0;
        }
        VFN(self, 0x34, VFn34)(self, 0);
        fn_1_DE72C(self);
        AT(s32, self, 0xE4) = 3;
        return 1;
    }
    return 1;
}
