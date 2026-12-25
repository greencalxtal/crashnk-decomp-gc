// main_rel unit .text 0xDC770-0xDD11C (weapons, items, power-ups): per-frame
// update of a placed pickup/crate object: sounds, model, animation, owner kart,
// spin and placement.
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

struct Quat {
    f32 s;
    f32 pad[3];
    f32 v[4];
};

extern "C" {

double sin(double x);

extern void* lbl_1_bss_16CB0;
extern void* lbl_1_bss_28B0;
extern void* lbl_1_bss_43CDC;
extern void* lbl_1_bss_84C0;
extern u8 lbl_1_bss_37A14[];
extern f32 lbl_1_bss_37A10;
extern char lbl_1_data_122B0[];
extern f32 lbl_1_rodata_15788;
extern f32 lbl_1_rodata_1578C;
extern f32 lbl_1_rodata_15790;
extern f32 lbl_1_rodata_15794;
extern f32 lbl_1_rodata_15798;
extern f32 lbl_1_rodata_1579C;
extern f32 lbl_1_rodata_157A0;

void fn_1_1032D0(void* mgr, s32 id, f32* pos, s32 a, f32 c, f32 d);
void fn_1_103308(void* mgr, s32 id);
s32 fn_1_1031B8(void* mgr, const char* name, f32* pos, s32 a, s32 b, f32 c, f32 d);
void* fn_1_68E30(void* pool, const char* name, s32 flags);
void fn_1_184708(void* self, void* arg);
void fn_1_6C160(void* obj, s32 state, s32 arg);
void* fn_1_DEAC0(void* spec);
void fn_1_61130(void* kart, void* obj);
void fn_1_611CC(void* kart, void* obj);
u8 fn_1_6BF4C(void* obj, s32 state);
void fn_1_60F48(void* kart, void* obj, s32 index);
void fn_1_6103C(void* kart, void* obj, s32 index);
void fn_1_5AF9C(Quat* out, Quat* orientation, Quat* rotation);
void fn_1_6C33C(void* obj, f32* pos);
void fn_1_DD190(f32* out, f32* in);
void fn_1_DD11C(f32* out, f32* in);
void fn_1_6C3A8(void* obj, f32* rot);
void fn_1_6C0D8(void* obj);
void fn_1_6C4C0(void* obj);
void fn_1_CFA64(void* self);

}  // extern "C"

static inline void copy3(f32* d, const f32* s) {
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
}

static inline s32 play(const char* name, f32* pos) {
    return fn_1_1031B8(PTRAT(lbl_1_bss_43CDC, 0), name, pos, 0, 0,
                       lbl_1_rodata_15788, lbl_1_rodata_15790);
}

static inline f32 seconds() {
    return lbl_1_rodata_1578C * (f32)U32AT(PTRAT(lbl_1_bss_84C0, 0x4), 0xC);
}

extern "C" void fn_1_DC770(void* self) {
    u8* spec = (u8*)PTRAT(self, 0x8);
    f32 pos[3];

    if (U8AT(spec, 0x90) != 0) {
        if (S32AT(self, 0x24) != -1) {
            copy3(pos, (f32*)(spec + 0xC));
            fn_1_1032D0(PTRAT(lbl_1_bss_43CDC, 0), S32AT(self, 0x24), pos, 0,
                        seconds() - F32AT(self, 0x28), lbl_1_rodata_15790);
        }
    } else if (S32AT(self, 0x24) != -1) {
        fn_1_103308(PTRAT(lbl_1_bss_43CDC, 0), S32AT(self, 0x24));
        S32AT(self, 0x24) = -1;
    }

    if (PTRAT(self, 0x14) == 0) {
        const char* event;
        if (U8AT(spec, 0xA0) != 0) {
            PTRAT(self, 0x14) = fn_1_68E30(PTRAT(lbl_1_bss_16CB0, 0), lbl_1_data_122B0 + 0x4, 0);
            event = lbl_1_data_122B0 + 0x1C;
        } else if (U8AT(spec, 0xA1) != 0) {
            PTRAT(self, 0x14) = fn_1_68E30(PTRAT(lbl_1_bss_16CB0, 0), lbl_1_data_122B0 + 0x30, 0);
            U8AT(PTRAT(PTRAT(self, 0x14), 0), 0xF8) = 1;
            void* model = PTRAT(PTRAT(self, 0x14), 0);
            F32AT(model, 0xEC) = lbl_1_rodata_15790;
            F32AT(model, 0xF0) = lbl_1_rodata_15790;
            F32AT(model, 0xF4) = lbl_1_rodata_15790;
            fn_1_184708(PTRAT(model, 0x1C), model);
            event = lbl_1_data_122B0 + 0x44;
        } else if (U8AT(spec, 0xA2) != 0) {
            PTRAT(self, 0x14) = fn_1_68E30(PTRAT(lbl_1_bss_16CB0, 0), lbl_1_data_122B0 + 0x58, 0);
            event = lbl_1_data_122B0 + 0x70;
        } else if (U8AT(spec, 0xA4) != 0) {
            PTRAT(self, 0x14) = fn_1_68E30(PTRAT(lbl_1_bss_16CB0, 0), lbl_1_data_122B0 + 0x84, 0);
            event = lbl_1_data_122B0 + 0x98;
        } else {
            PTRAT(self, 0x14) = fn_1_68E30(PTRAT(lbl_1_bss_16CB0, 0), lbl_1_data_122B0 + 0xAC, 0);
            event = lbl_1_data_122B0 + 0xC0;
        }
        if (S32AT(PTRAT(lbl_1_bss_28B0, 0), 0x180) != 6) {
            copy3(pos, (f32*)((u8*)PTRAT(self, 0x8) + 0xC));
            play(event, pos);
        }
    }

    if (U8AT(spec, 0xA0) != 0 || U8AT(spec, 0xA2) != 0 || U8AT(spec, 0xA1) != 0 ||
        U8AT(spec, 0xA4) != 0) {
        if (U8AT(spec, 0x90) != 0) {
            void* obj = PTRAT(self, 0x14);
            if ((U8AT(obj, 0x1E) == 3 && U8AT(obj, 0x1C) != 0) || U8AT(obj, 0x1E) == 5) {
                fn_1_6C160(obj, 5, 0);
            } else {
                fn_1_6C160(obj, 3, 0);
                if (U8AT(spec, 0xA1) != 0 && S32AT(self, 0x24) == -1) {
                    copy3(pos, (f32*)(spec + 0xC));
                    F32AT(self, 0x28) = lbl_1_rodata_15788;
                    S32AT(self, 0x24) = play(lbl_1_data_122B0 + 0xD4, pos);
                }
            }
        } else if (U8AT(spec, 0xA3) != 0) {
            fn_1_6C160(PTRAT(self, 0x14), 6, 0);
        } else {
            fn_1_6C160(PTRAT(self, 0x14), 0, 0);
        }
    } else if (U8AT(spec, 0x90) != 0) {
        void* obj = PTRAT(self, 0x14);
        if ((U8AT(obj, 0x1E) == 3 && U8AT(obj, 0x1C) != 0) || U8AT(obj, 0x1E) == 4) {
            fn_1_6C160(obj, 4, 0);
            if (S32AT(self, 0x24) == -1) {
                copy3(pos, (f32*)(spec + 0xC));
                F32AT(self, 0x28) = seconds();
                play(lbl_1_data_122B0 + 0xE8, pos);
                S32AT(self, 0x24) = play(lbl_1_data_122B0 + 0xFC, pos);
            }
        } else {
            fn_1_6C160(obj, 3, 0);
        }
    } else if (U8AT(spec, 0xA3) != 0) {
        fn_1_6C160(PTRAT(self, 0x14), 6, 0);
    } else if (U8AT(spec, 0x40) != 0) {
        fn_1_6C160(PTRAT(self, 0x14), 0, 0);
    } else {
        fn_1_6C160(PTRAT(self, 0x14), 2, 0);
        F32AT(PTRAT(PTRAT(self, 0x14), 0), 0x114) = lbl_1_rodata_15794;
    }

    void* kart = fn_1_DEAC0(spec);
    if (kart == 0 || U8AT(PTRAT(self, 0x14), 0x1E) != 3) {
        void* old = PTRAT(self, 0x18);
        if (old != kart) {
            if (old != 0) {
                if (U8AT(PTRAT(self, 0x8), 0xA1) != 0) {
                    fn_1_61130(old, PTRAT(self, 0x14));
                } else {
                    fn_1_611CC(old, PTRAT(self, 0x14));
                }
                if (fn_1_6BF4C(PTRAT(self, 0x14), 1) == 0) {
                    U8AT(PTRAT(PTRAT(self, 0x14), 0), 0x60) = 1;
                }
                PTRAT(self, 0x18) = 0;
            }
            if (kart != 0) {
                fn_1_6BF4C(PTRAT(self, 0x14), 0);
                U8AT(PTRAT(PTRAT(self, 0x14), 0), 0x60) = 0;
                if (U8AT(PTRAT(self, 0x8), 0xA1) != 0) {
                    fn_1_60F48(kart, PTRAT(self, 0x14), 0);
                } else {
                    fn_1_6103C(kart, PTRAT(self, 0x14), 0);
                }
                PTRAT(self, 0x18) = kart;
            }
        }
    }

    if (U8AT(spec, 0xA3) != 0) {
        if (U8AT(self, 0x1C) == 0) {
            U8AT(self, 0x1C) = 1;
            F32AT(self, 0x20) = lbl_1_rodata_15788;
        }
    } else {
        U8AT(self, 0x1C) = 0;
    }

    if (U8AT(self, 0x1C) != 0) {
        if (lbl_1_bss_37A14[0] == 0) {
            lbl_1_bss_37A14[0] = 1;
            lbl_1_bss_37A10 = lbl_1_rodata_15798;
        }
        f32 dt = (f32)U32AT(PTRAT(lbl_1_bss_84C0, 0x4), 0x8) / lbl_1_rodata_1579C;
        F32AT(self, 0x20) = dt * lbl_1_bss_37A10 + F32AT(self, 0x20);

        Quat base, spin, spun;
        s32 i;
        base.s = F32AT(spec, 0x20);
        for (i = 0; i < 4; i++) {
            base.v[i] = F32AT(spec, 0x30 + i * 4);
        }
        f32 angle = lbl_1_rodata_157A0 * F32AT(self, 0x20);
        spin.s = (f32)cos(angle);
        // Retail never writes the axis w; zero here.
        spin.v[0] = lbl_1_rodata_15788;
        spin.v[1] = lbl_1_rodata_15788;
        spin.v[2] = lbl_1_rodata_15790;
        spin.v[3] = 0.0f;
        f32 s = (f32)sin(angle);
        spin.v[0] *= s;
        spin.v[1] *= s;
        spin.v[2] *= s;
        fn_1_5AF9C(&spun, &base, &spin);  // also updates base in place

        f32 at[4];
        f32 rot[4];
        copy3(at, (f32*)(spec + 0xC));
        at[3] = 0.0f;
        fn_1_6C33C(PTRAT(self, 0x14), at);
        fn_1_DD190(rot, (f32*)&base);
        fn_1_6C3A8(PTRAT(self, 0x14), rot);
        fn_1_6C0D8(PTRAT(self, 0x14));
        fn_1_6C4C0(PTRAT(self, 0x14));
    } else if (PTRAT(self, 0x18) != 0) {
        void* obj = PTRAT(self, 0x14);
        if (U8AT(obj, 0x1E) == 3) {
            f32 rot[4];
            copy3(pos, (f32*)((u8*)PTRAT(self, 0x18) + 0x58));
            fn_1_6C33C(obj, pos);
            fn_1_DD11C(rot, (f32*)((u8*)PTRAT(self, 0x18) + 0x64));
            fn_1_6C3A8(PTRAT(self, 0x14), rot);
            fn_1_6C0D8(PTRAT(self, 0x14));
            fn_1_6C4C0(PTRAT(self, 0x14));
        } else {
            f32 rot[4];
            pos[0] = pos[1] = pos[2] = lbl_1_rodata_15788;
            fn_1_6C33C(obj, pos);
            rot[0] = rot[1] = rot[2] = lbl_1_rodata_15788;
            rot[3] = lbl_1_rodata_15790;
            fn_1_6C3A8(PTRAT(self, 0x14), rot);
            fn_1_6C0D8(PTRAT(self, 0x14));
        }
    } else {
        fn_1_CFA64(self);
    }
}
