// REL unit .text 0xEB5AC..0xEBD24 (hot census functions, HUD): per-frame
// update of one HUD widget driver (fn_1_EB5AC: cooldown/flag handling, the
// fade/scale pulse on its +0xE4/+0x60 widget) and the position state machine
// of a HUD element (fn_1_EB95C: six-state timer interpolation between the
// +0x108 and +0x128 vectors through fn_800AD840, visibility via the +0x2C
// vtable slot, position publish through fn_1_ED0E8).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md):
// - fn_1_EB5AC: same calls, field offsets and float updates as retail; mwcc
//   schedules the scale temporaries and the <= 0 reset compare differently.
// - fn_1_EB95C: same calls, vtable slots, field offsets and state
//   transitions; mwcc assigns the temporaries and the state switch
//   differently.
//
// Every call argument count and every field offset below was read from the
// retail disassembly (build/GCNE7D/main_rel/asm/auto/tu_0eb5ac.s), not from
// the m2c draft: m2c invents float arguments from leftover registers
// (fn_800AAE38 takes a quaternion out and three Euler floats, fn_1_6C4B4
// takes one argument, fn_800AD840's t is the +0x100 progress in f1).

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

#define U8(p, off) (*(u8*)((u8*)(p) + (off)))
#define S32(p, off) (*(s32*)((u8*)(p) + (off)))
#define F32(p, off) (*(f32*)((u8*)(p) + (off)))
#define PTR(p, off) (*(void**)((u8*)(p) + (off)))
#define VTP4(p) (*(void***)((u8*)(p) + 4))

extern "C" void* lbl_1_bss_84C0;
extern "C" void* lbl_1_bss_1ED2C;
extern "C" void* lbl_1_bss_43CDC;
extern "C" void* lbl_1_bss_12C5C;
extern "C" u8 lbl_1_data_1373C[];
extern "C" f32 lbl_1_rodata_159C8;
extern "C" f32 lbl_1_rodata_159CC;
extern "C" f32 lbl_1_rodata_159D4;
extern "C" f32 lbl_1_rodata_159E8;
extern "C" f32 lbl_1_rodata_15A08;

extern "C" s32 fn_1_EC524(void*, s32, s32);
extern "C" void fn_1_1031B8(void*, void*, f32, f32, s32, s32, s32);
extern "C" void fn_800AAE38(void*, f32, f32, f32);
extern "C" void fn_1_6C3A8(void*, void*);
extern "C" void* fn_1_6C4B4(void*);
extern "C" void fn_800A70F4(void*, void*);
extern "C" void* fn_1_4EDC8(void*, s32);
extern "C" u8 fn_1_EC3D4(void*);
extern "C" void fn_800AD840(f32*, f32*, f32*, f32);
extern "C" void fn_1_ED0E8(void*, void*);

typedef void (*VFnV)(void*, s32);

static inline u8* frame() {
    return *(u8**)((u8*)lbl_1_bss_84C0 + 4);
}

#define FRAME_DELTA (*(s32*)(frame() + 8))
#define FRAME_DT ((f32)FRAME_DELTA / lbl_1_rodata_159E8)

extern "C" void fn_1_EB5AC(void* self) {
    void* widget = PTR(self, 0xE4);
    f32 total = F32(self, 0x114);
    f32 amp = widget != 0 ? F32(self, 0x118)
                          : lbl_1_rodata_15A08 * F32(self, 0x118);
    f32 one = widget != 0 ? lbl_1_rodata_159D4 : lbl_1_rodata_159D4;
    f32 dt = FRAME_DT;
    void* g = lbl_1_bss_1ED2C;

    if (S32(self, 0x150) == 0) {
        s32 flags = S32(g, 0x1D8);
        if ((flags & 1) && S32(self, 0xE8) == 1) {
            S32(self, 0x150) = 0xBB8;
            S32(g, 0x1D8) = S32(g, 0x1D8) & ~1;
        } else if ((flags & 8) && S32(self, 0xE8) == 0) {
            S32(self, 0x150) = 0xBB8;
            S32(g, 0x1D8) = S32(g, 0x1D8) & ~8;
        } else if ((flags & 4) && fn_1_EC524(self, S32(self, 0xE8), 6) != 0) {
            S32(self, 0x150) = 0xBB8;
            S32(g, 0x1D8) = S32(g, 0x1D8) & ~4;
        }
    } else if (S32(self, 0x150) > 0) {
        S32(self, 0x150) = S32(self, 0x150) - FRAME_DELTA;
        if (S32(self, 0x150) < 0) {
            S32(self, 0x150) = 0;
        }
    }

    void* draw = widget != 0 ? widget : PTR(self, 0x60);
    s32 active = 1;
    if (S32(self, 0x150) <= 0) {
        if (!(S32(g, 0x198) > 0 && widget != 0)) {
            active = 0;
        }
    }

    if (draw == 0) {
        return;
    }
    if (active == 0 && !(F32(self, 0xEC) > lbl_1_rodata_159CC)) {
        return;
    }

    F32(self, 0xEC) = F32(self, 0xEC) - dt;
    if (F32(self, 0xEC) <= lbl_1_rodata_159CC) {
        if (active == 0 && U8(self, 0xF0) == 0) {
            F32(self, 0xEC) = lbl_1_rodata_159CC;
            U8(self, 0xF0) = 0;
            goto apply;
        }
        if (widget != 0 && U8(self, 0xF0) == 0) {
            fn_1_1031B8(lbl_1_bss_43CDC, lbl_1_data_1373C,
                        lbl_1_rodata_159CC, lbl_1_rodata_159D4, 0, 0, 0);
        }
        U8(self, 0xF0) = (u8)(U8(self, 0xF0) == 0);
        F32(self, 0xEC) = total;
    }
apply:
    {
        f32 quat[4];
        fn_800AAE38(quat, lbl_1_rodata_159C8, lbl_1_rodata_159CC,
                    lbl_1_rodata_159CC);
        fn_1_6C3A8(draw, quat);
        f32 scale;
        f32 vec[3];
        if (U8(self, 0xF0) != 0) {
            scale = amp * (lbl_1_rodata_159D4 - F32(self, 0xEC) / total)
                    + one;
        } else {
            scale = amp * (F32(self, 0xEC) / total) + one;
        }
        vec[0] = scale;
        vec[1] = scale;
        vec[2] = scale;
        fn_800A70F4(fn_1_6C4B4(draw), vec);
    }
}

extern "C" void fn_1_EB95C(void* self) {
    f32 dt = FRAME_DT;
    if (U8(self, 0x124) == 0) {
        return;
    }
    void* ent = fn_1_4EDC8(lbl_1_bss_12C5C, S32(self, 0x1C));
    f32 sp[3];
    sp[0] = F32(self, 0x30);
    sp[1] = F32(self, 0x34);
    sp[2] = F32(self, 0x38);
    if (ent == 0) {
        return;
    }

    u8 on = fn_1_EC3D4(self);
    u8 publish = 0;
    u8 visible = 1;
    if (on != 0 && (lbl_1_rodata_159CC == dt
                    || S32(lbl_1_bss_1ED2C, 0x198) > 0)) {
        S32(self, 0xFC) = 5;
    }

    switch (S32(self, 0xFC)) {
    case 0:
        if (on != 0) {
            S32(self, 0xFC) = 5;
        } else {
            F32(self, 0x104) = F32(self, 0x104) - dt;
            if (F32(self, 0x104) <= lbl_1_rodata_159CC) {
                S32(self, 0xFC) = 1;
            }
        }
        break;
    case 3:
        visible = 0;
        if (on == 0) {
            S32(self, 0xFC) = 2;
        } else {
            F32(self, 0x104) = F32(self, 0x104) - dt;
            if (F32(self, 0x104) <= lbl_1_rodata_159CC) {
                S32(self, 0xFC) = 4;
            }
        }
        break;
    case 2:
        if (on != 0) {
            publish = 1;
            F32(self, 0x104) = F32(self, 0x138);
            F32(self, 0x100) = lbl_1_rodata_159CC;
            S32(self, 0xFC) = 3;
            sp[0] = F32(self, 0x128);
            sp[1] = F32(self, 0x12C);
            sp[2] = F32(self, 0x130);
        }
        visible = 0;
        break;
    case 4:
        if (on == 0) {
            S32(self, 0xFC) = 1;
            F32(self, 0x100) = lbl_1_rodata_159D4 - F32(self, 0x100);
        } else {
            F32(self, 0x100) = F32(self, 0x100) + F32(self, 0x134) * dt;
            if (F32(self, 0x100) >= lbl_1_rodata_159D4) {
                S32(self, 0xFC) = 5;
                sp[0] = F32(self, 0x108);
                sp[1] = F32(self, 0x10C);
                sp[2] = F32(self, 0x110);
            } else {
                fn_800AD840(sp, (f32*)((u8*)self + 0x128),
                            (f32*)((u8*)self + 0x108), F32(self, 0x100));
            }
            publish = 1;
        }
        break;
    case 5:
        if (on == 0) {
            F32(self, 0x104) = F32(self, 0x138);
            S32(self, 0xFC) = 0;
            F32(self, 0x100) = lbl_1_rodata_159CC;
        }
        publish = 1;
        sp[0] = F32(self, 0x108);
        sp[1] = F32(self, 0x10C);
        sp[2] = F32(self, 0x110);
        break;
    case 1:
        if (on != 0) {
            S32(self, 0xFC) = 4;
            F32(self, 0x100) = lbl_1_rodata_159D4 - F32(self, 0x100);
        } else {
            F32(self, 0x100) = F32(self, 0x100) + F32(self, 0x134) * dt;
            if (F32(self, 0x100) >= lbl_1_rodata_159D4) {
                S32(self, 0xFC) = 2;
                sp[0] = F32(self, 0x128);
                sp[1] = F32(self, 0x12C);
                sp[2] = F32(self, 0x130);
            } else {
                fn_800AD840(sp, (f32*)((u8*)self + 0x108),
                            (f32*)((u8*)self + 0x128), F32(self, 0x100));
            }
            publish = 1;
        }
        break;
    default:
        break;
    }

    if (visible != U8(self, 0x44)) {
        ((VFnV)VTP4(self)[0x2C / 4])(self, visible);
        void* child = PTR(self, 0xF4);
        ((VFnV)VTP4(child)[0x2C / 4])(child, visible);
    }
    if (publish != 0) {
        fn_1_ED0E8(self, sp);
    }
}
