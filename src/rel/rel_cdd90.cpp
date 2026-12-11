// REL unit .text 0xCDD90..0xCEE98 (weapons: weapon HUD state machine and
// item icon bookkeeping, two hot census functions of auto unit tu_0cd874;
// fn_1_CD874, fn_1_CDA4C and fn_1_CDBAC stay auto).
//
// fn_1_CDD90 creates the icon widgets on first use, picks the current item
// from the mounted weapon's slot table, updates the +0x18/+0x1C selection,
// measures the distance to the ray hit and drives the two icon widgets with
// the state machine on the mount's +0x3C state.
// fn_1_CE744 rebuilds the item icon set, maintains the five icon handles at
// +0x28, releases the +0x30 icon and ends with fn_1_CCACC.
//
// Names are retail symbols; offsets and call targets are from
// build/GCNE7D/main_rel/asm/auto/tu_0cd874.s. Retail's distance code also
// normalises the direction into dead stack slots; only the length is used, so
// this writes sqrtf() of the squared distance.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

#include "fake_tgmath.h"

struct Vec3 {
    f32 x, y, z;
};

struct Vec4 {
    f32 x, y, z, w;
};

// Object at self+8.
struct Mount {
    u8 pad0[0xC];
    f32 x;        // 0x0C
    f32 y;        // 0x10
    f32 z;        // 0x14
    u8 pad18[8];
    u32 f20;      // 0x20
    u32 f24;      // 0x24
    Vec4 basis;   // 0x28
    u8 f38;       // 0x38
    u8 pad39[3];
    s32 state;    // 0x3C
    u8 flag40;    // 0x40
};

// Object returned by fn_1_4EDC8 (the ray hit).
struct Hit {
    u8 pad0[0x58];
    f32 x;        // 0x58
    f32 y;        // 0x5C
    f32 z;        // 0x60
    u8 pad64[0xC00];
    s32 fC64;     // 0xC64
};

struct Ref {
    u8 pad0[4];
    s32 count;    // 0x04
};

// Widget instance behind a handle.
struct Widget {
    u8 pad0[0x1C];
    u32 f1C;      // 0x1C
    u8 pad20[0x90];
    f32 fB0;      // 0xB0
    u8 padB4[0x18];
    Ref* fCC;     // 0xCC
    Ref* fD0;     // 0xD0
    u8 padD4[0x18];
    f32 fEC;      // 0xEC
    f32 fF0;      // 0xF0
    f32 fF4;      // 0xF4
    u8 fF8;       // 0xF8
    u8 padF9[0x1B];
    f32 f114;     // 0x114
};

struct Handle {
    Widget* obj;  // 0x00
    u8 pad4[0x18];
    u8 b1C;       // 0x1C
    u8 pad1D;
    signed char b1E;  // 0x1E
};

struct SlotEntry {
    u8 pad0[4];
    void* f4;     // 0x04
    u8 pad8[8];
    u32 f10;      // 0x10
};

struct ManagerSub {
    u8 pad0[8];
    SlotEntry* f8;  // 0x08
};

struct Manager {
    u8 pad0[0x34];
    ManagerSub* f34;  // 0x34
    u8 pad38[0x28];
    s32 f60;          // 0x60
    u8 pad64[0x130];
    u8 f194;          // 0x194
};

struct StaticFloats {
    u8 pad0[0x688];
    f32 f688;      // 0x688
    u8 f68C;       // 0x68C
    f32 f690;      // 0x690
    u8 f694;       // 0x694
    f32 f698;      // 0x698
    u8 f69C;       // 0x69C
    f32 f6A0;      // 0x6A0
    u8 f6A4;       // 0x6A4
    f32 f6A8;      // 0x6A8
    u8 f6AC;       // 0x6AC
};

struct RaceCfg {
    u8 pad0[0x324];
    f32 f324;      // 0x324
    f32 f328;      // 0x328
    f32 f32C;      // 0x32C
};

struct Self {
    u8 pad0[8];
    Mount* mount;   // 0x08
    u8 padC[8];
    s32 f14;        // 0x14
    s32 f18;        // 0x18
    s32 f1C;        // 0x1C
    u8 pad20[4];
    Handle* w24;    // 0x24
    Handle* p28[5]; // 0x28..0x38
    Widget** p30;   // 0x30 (icon object owned by the item display)
    u8 pad34[8];
    Handle* w3C;    // 0x3C
    u8 pad40[0xC];
    Handle* w4C;    // 0x4C
    Handle* w50;    // 0x50
    u8 b54;         // 0x54
    u8 pad55[3];
    Handle* w58;    // 0x58
    u8 b5C;         // 0x5C
    u8 b5D;         // 0x5D
    u8 b5E;         // 0x5E
    u8 pad5F;
    s32 f60;        // 0x60
    u8 pad64[4];
    s32 h68;        // 0x68
    s32 h6C;        // 0x6C
    s32 timer70;    // 0x70
    u8 b74;         // 0x74
};

extern "C" {

extern void* lbl_1_bss_16CB0;
extern void* lbl_1_bss_12C5C;
extern void* lbl_1_bss_1ED2C;
extern void* lbl_1_bss_43CDC;
extern void* lbl_1_bss_3ECE4;
extern void* lbl_1_bss_4AD4;
extern void* lbl_1_bss_7178;
extern void* lbl_1_bss_C50C;
extern void* lbl_1_bss_28B0;
extern StaticFloats lbl_1_bss_33E48;
extern char lbl_1_data_11B88[];

void fn_1_6C33C(Handle* w, const Vec3* v);
void fn_1_CD800(f32* out, const f32* in);
void fn_1_6C3A8(Handle* w, const f32* m);
void fn_1_6C160(Handle* w, s32 a, s32 b);
void fn_1_6C43C(Handle* w, u32 enable);
void fn_1_6C4C0(Handle* w);
void fn_1_6C0D8(Handle* w);
void fn_1_6C5CC(Handle* w, f32 value);
void* fn_1_68E30(void* pool, const char* name, s32 arg);
u8 fn_8003D81C(void* a, const char* name);
u8 fn_1_7FF08(void* mgr, u32 a, s32 index);
u8 fn_1_7F6F0(void* mgr, u32 a, s32 b, s32 index);
s32 fn_1_7FEC0(void* mgr, u32 a, s32 index);
s32 fn_1_7FEE4(void* mgr, u32 a, s32 index, s32 value);
u8 fn_1_8020C(void* mgr, u32 a, s32 index);
s32 fn_1_801E8(void* mgr, u32 a, s32 index);
u32 fn_1_7FF50(void* mgr, s32 id);
u8 fn_1_7FF2C(void* mgr, s32 a, s32 b);
void fn_1_7F734(void* mgr, u32 a, s32 b);
u32 fn_1_1031B8(void* mgr, const char* name, const Vec3* pos, s32 a, s32 b,
                f32 f1, f32 f2);
void* fn_1_4EDC8(void* list, s32 arg);
s32 fn_1_13E8C(void* a, s32 b);
s32 fn_1_147AC(s32 a, s32* b, s32 c);
void fn_1_19AC0();
void fn_1_19AEC(s32 a);
u8 fn_1_19AD8(s32 a);
u8 fn_1_19B04(s32 a);
u8 fn_1_3BAC8(void* a);
void fn_1_20910(void* a, s32 b);
s32 fn_1_209B0(void* a);
void fn_1_CDA4C(Self* self);
void fn_1_CDBAC(Self* self, s32 n);
void fn_1_CEE98(Self* self);
void fn_1_CCACC(Self* self);
void fn_1_69010(void* pool, void* ptr);
void fn_800590E4(Ref* r);

static void setPos(Handle* w, const Mount* m) {
    Vec3 v;
    v.x = m->x;
    v.y = m->y;
    v.z = m->z;
    fn_1_6C33C(w, &v);
}

static void releaseSlot(Ref** slot) {
    Ref* r = *slot;
    if (r != 0) {
        r->count--;
        if ((r->count & 0x7FFFFF) == 0)
            fn_800590E4(r);
    }
    *slot = 0;
}

void fn_1_CDD90(Self* self) {
    Mount* m = self->mount;
    void* mgr = lbl_1_bss_1ED2C;

    if (self->b54 != 0) {
        self->w58 = (Handle*)fn_1_68E30(lbl_1_bss_16CB0,
                                        lbl_1_data_11B88 + 0x100, 0);
        self->w58->obj->f114 = 6.0f;
        setPos(self->w58, m);
        {
            f32 mat[4];
            fn_1_CD800(mat, &m->basis.x);
            fn_1_6C3A8(self->w58, mat);
        }
        fn_1_6C4C0(self->w58);
        if (fn_8003D81C(((Manager*)mgr)->f34->f8[m->f20].f4,
                        lbl_1_data_11B88 + 0x110) == 0 ||
            *(s32*)((char*)lbl_1_bss_28B0 + 0x17C) == 0x13) {
            self->w4C = (Handle*)fn_1_68E30(lbl_1_bss_16CB0,
                                           lbl_1_data_11B88 + 0x120, 0);
        } else {
            self->w4C = (Handle*)fn_1_68E30(lbl_1_bss_16CB0,
                                           lbl_1_data_11B88 + 0x134, 0);
        }
        self->w4C->obj->f114 = 6.0f;
        self->b54 = 0;
    }

    // Current item of the mounted weapon.
    u32 itemKind = m->f24;
    s32 sel = 0;
    s32 item = 0;
    for (s32 i = 0; i <= 6; i++) {
        if (fn_1_7FF08(mgr, m->f20, i) == 0)
            continue;
        if (fn_1_7F6F0(mgr, m->f20, 0, i) == 0) {
            sel = fn_1_7FEC0(mgr, m->f20, i);
            item = fn_1_7FEE4(mgr, m->f20, i, sel);
            break;
        }
        if (fn_1_8020C(mgr, itemKind, i) != 0)
            continue;
        break;
    }
    if (item == 0)
        sel = 0;
    self->f18 = sel;
    if ((self->f18 != 0 && self->f14 == 0) ||
        (self->f18 == 0 && self->f14 != 0) || self->f1C != item) {
        self->f1C = item;
        fn_1_CDA4C(self);
    }

    // Distance to the ray hit.
    Hit* hit = (Hit*)fn_1_4EDC8(lbl_1_bss_12C5C, 0);
    if (hit != 0) {
        f32 dx = m->x - hit->x;
        f32 dy = m->y - hit->y;
        f32 dz = m->z - hit->z;
        f32 dist2 = dz * dz + (dx * dx + dy * dy);
        f32 dist = sqrtf(dist2);
        if (lbl_1_bss_33E48.f6A4 == 0) {
            lbl_1_bss_33E48.f6A4 = 1;
            lbl_1_bss_33E48.f6A0 = 25.0f;
        }
        if (lbl_1_bss_33E48.f6AC == 0) {
            lbl_1_bss_33E48.f6AC = 1;
            lbl_1_bss_33E48.f6A8 = 35.0f;
        }
        if (dist < ((RaceCfg*)lbl_1_bss_3ECE4)->f324)
            self->b74 = 1;
        else if (dist < ((RaceCfg*)lbl_1_bss_3ECE4)->f328)
            self->b74 = 0;
    }

    Handle* w4C = self->w4C;
    Handle* w58 = self->w58;
    s32 mountState = m->state;
    signed char k4C = w4C->b1E;
    signed char k58 = w58 ? w58->b1E : 1;
    u8 b4C = w4C->b1C;
    u8 b58 = w58 ? w58->b1C : 1;

    s32 mode = 0;
    s32 bar = 0;
    u8 enable = 0;

    if (mountState == 2 || (mountState == 3 && self->b5C != 0)) {
        // Active item: animation bookkeeping shared by states 2 and 3.
        s32 r24 = fn_1_13E8C(lbl_1_bss_4AD4, 0);
        self->b5C = 1;
        if (self->f60 == 4)
            self->f60 = fn_1_209B0(lbl_1_bss_7178);
        fn_1_20910(lbl_1_bss_7178, 1);
        Hit* h = (Hit*)fn_1_4EDC8(lbl_1_bss_12C5C, 0);
        if (h != 0)
            h->fC64 = 0;
        s32 one = 1;
        s32 anim = fn_1_147AC(r24, &one, 1);
        if (self->b5D == 0 && self->b5E == 0) {
            fn_1_19AC0();
            self->b5D = 1;
        }
        if (self->b5D != 0 && fn_1_19AD8(anim) == 0) {
            mode = 2;
            bar = 0;
            enable = 1;
        } else {
            if ((k58 == 3 && b58 != 0) || k58 == 1) {
                bar = 1;
                if (self->h68 == -1) {
                    Vec3 v;
                    v.x = m->x;
                    v.y = m->y;
                    v.z = m->z;
                    self->h68 = (s32)fn_1_1031B8(
                        lbl_1_bss_43CDC, lbl_1_data_11B88 + 0x144, &v, 0, 0,
                        0.0f, 1.0f);
                }
            } else {
                bar = 3;
                if (self->h6C == -1) {
                    Vec3 v;
                    v.x = m->x;
                    v.y = m->y;
                    v.z = m->z;
                    self->h6C = (s32)fn_1_1031B8(
                        lbl_1_bss_43CDC, lbl_1_data_11B88 + 0x158, &v, 0, 0,
                        0.0f, 1.0f);
                }
            }
            if (bar == 1) {
                enable = 0;
                if ((k4C == 3 && b4C != 0) || k4C == 1) {
                    mode = 1;
                    if (self->b5D != 0) {
                        self->b5D = 0;
                        self->b5E = 1;
                        fn_1_19AEC(anim);
                    }
                    if (self->b5E == 0 || fn_1_19B04(anim) != 0) {
                        if (self->f60 != 4) {
                            fn_1_20910(lbl_1_bss_7178,
                                        fn_1_3BAC8(lbl_1_bss_C50C) ? 1 : 0);
                            self->f60 = 4;
                        }
                        self->b5E = 0;
                        fn_1_7F734(lbl_1_bss_1ED2C,
                                   ((Manager*)mgr)->f34->f8[m->f20].f10, 0);
                        self->b5C = 0;
                    }
                } else {
                    mode = 3;
                }
            } else {
                enable = 1;
                mode = 2;
            }
        }
    } else {
        switch (mountState) {
        case 1:
            mode = 2;
            bar = 0;
            enable = 1;
            break;
        case 3:
            if (self->f60 != 4) {
                fn_1_20910(lbl_1_bss_7178,
                            fn_1_3BAC8(lbl_1_bss_C50C) ? 1 : 0);
                self->f60 = 4;
            }
            if (self->b74 != 0) {
                if (k4C != 1 && k4C != 3) {
                    Vec3 v;
                    v.x = m->x;
                    v.y = m->y;
                    v.z = m->z;
                    self->h68 = (s32)fn_1_1031B8(
                        lbl_1_bss_43CDC, lbl_1_data_11B88 + 0x144, &v, 0, 0,
                        0.0f, 1.0f);
                    mode = 3;
                } else if (k4C == 3) {
                    mode = b4C ? 1 : 3;
                } else {
                    mode = 1;
                }
            } else {
                switch (k4C) {
                case 1:
                case 3:
                    mode = 6;
                    break;
                case 6:
                    mode = b4C ? 2 : 6;
                    break;
                default:
                    mode = 2;
                    break;
                }
            }
            bar = 1;
            enable = 0;
            break;
        case 0:
        default:
            mode = 0;
            bar = 0;
            enable = 1;
            break;
        }
    }

    fn_1_6C43C(self->w58, enable == 0);
    if (self->w58 != 0) {
        fn_1_6C160(self->w58, bar, 0);
        fn_1_6C0D8(self->w58);
    }
    setPos(self->w4C, m);
    {
        f32 mat[4];
        fn_1_CD800(mat, &m->basis.x);
        fn_1_6C3A8(self->w4C, mat);
    }
    fn_1_6C160(self->w4C, mode, 0);
    fn_1_6C4C0(self->w4C);
    fn_1_6C0D8(self->w4C);
}


void fn_1_CE744(Self* self) {
    Mount* m = self->mount;
    void* mgr = lbl_1_bss_1ED2C;
    u32 itemKind = m->f24;
    s32 sel = 0;
    s32 item = 0;

    if (self->b54 != 0) {
        self->w3C = (Handle*)fn_1_68E30(lbl_1_bss_16CB0,
                                        lbl_1_data_11B88 + 0x170, 0);
        self->w3C->obj->f114 = 8.0f;
        fn_1_6C5CC(self->w3C, 1.0f);
        for (s32 i = 0; i < 5; i++)
            if (self->p28[i] != 0)
                fn_1_6C5CC(self->p28[i], 1.0f);
        if (m->flag40 != 0) {
            self->w4C = (Handle*)fn_1_68E30(lbl_1_bss_16CB0,
                                            lbl_1_data_11B88 + 0x184, 0);
            self->w4C->obj->f114 = 8.0f;
        } else {
            self->w4C = (Handle*)fn_1_68E30(lbl_1_bss_16CB0,
                                            lbl_1_data_11B88 + 0x19C, 0);
            self->w4C->obj->f114 = 8.0f;
            self->w50 = (Handle*)fn_1_68E30(lbl_1_bss_16CB0,
                                            lbl_1_data_11B88 + 0x1B0, 0);
            self->w50->obj->f114 = 8.0f;
        }
    }

    if (itemKind == 0x14 && m->flag40 == 0) {
        s32 n13 = fn_1_7FF50(mgr, 0xD);
        s32 n11 = fn_1_7FF50(mgr, 0xB);
        s32 n12 = fn_1_7FF50(mgr, 0xC);
        s32 total = n11 + (n13 + (n12 + fn_1_7FF50(mgr, 0xE)));
        item = 4 - total;
        if (item != 0) {
            sel = 0xB;
            item = 4;
        }
    } else {
        for (s32 i = 0; i <= 6; i++) {
            if (fn_1_7FF08(mgr, m->f20, i) == 0)
                continue;
            if (fn_1_7F6F0(mgr, m->f20, 0, i) == 0) {
                sel = fn_1_7FEC0(mgr, m->f20, i);
                item = fn_1_7FEE4(mgr, m->f20, i, sel);
                break;
            }
            if (fn_1_8020C(mgr, itemKind, i) != 0)
                continue;
            break;
        }
    }
    if (item == 0)
        sel = 0;
    self->f18 = sel;
    if ((self->f18 != 0 && self->f14 == 0) ||
        (self->f18 == 0 && self->f14 != 0) || self->f1C != item) {
        self->f1C = item;
        fn_1_CDA4C(self);
    }

    if (self->f14 == 0) {
        if (itemKind == 0x14 && m->flag40 == 0) {
            s32 n13 = fn_1_7FF50(mgr, 0xD);
            s32 n11 = fn_1_7FF50(mgr, 0xB);
            s32 n12 = fn_1_7FF50(mgr, 0xC);
            s32 total = n11 + (n13 + (n12 + fn_1_7FF50(mgr, 0xE)));
            u8 allow = 1;
            u8 pressed = 0;
            if (fn_1_7FF2C(mgr, 0x14, 3) != 0 ||
                fn_1_7FF2C(mgr, 0x14, 4) != 0)
                pressed = 1;
            if (pressed == 0 && fn_1_7FF2C(mgr, 0x14, 5) == 0)
                allow = 0;
            if (total == 4 && allow == 0) {
                fn_1_CDBAC(self, 3);
            } else {
                Widget** slot = self->p30;
                if (slot != 0) {
                    releaseSlot(&(*slot)->fCC);
                    releaseSlot(&(*slot)->fD0);
                    fn_1_69010(lbl_1_bss_16CB0, *slot);
                    self->p30 = 0;
                }
            }
        } else {
            Handle** icons = &self->w24;  // w24 is icon slot -1
            for (s32 i = 0; i <= 6; i++) {
                if (fn_1_7FF08(mgr, m->f20, i) == 0)
                    continue;
                if (i == 4)
                    fn_1_CEE98(self);
                u8 force = 0;
                if (i == 6) {
                    u8 any = 0;
                    if (fn_1_7FF2C(mgr, itemKind, 4) != 0 ||
                        fn_1_7FF2C(mgr, itemKind, 3) != 0 ||
                        fn_1_7FF2C(mgr, itemKind, 5) != 0)
                        any = 1;
                    force = any;
                }
                if (fn_1_7F6F0(mgr, m->f20, 0, i) != 0 &&
                    fn_1_8020C(mgr, itemKind, i) == 0 && force == 0) {
                    fn_1_CDBAC(self, fn_1_801E8(mgr, itemKind, i));
                    continue;
                }
                s32 kind = fn_1_801E8(mgr, itemKind, i);
                s32 slot = -1;
                if (kind < 6) {
                    if (kind < 2) {
                        if (kind >= 1)
                            slot = 0;
                    } else if (kind == 2) {
                        slot = 1;
                    } else {
                        slot = 2;
                    }
                } else if (kind < 0x10) {
                    slot = 3;
                }
                Handle* h = icons[slot + 1];
                if (h != 0) {
                    releaseSlot(&h->obj->fCC);
                    releaseSlot(&h->obj->fD0);
                    fn_1_69010(lbl_1_bss_16CB0, h);
                    icons[slot + 1] = 0;
                }
            }
        }
    }
    fn_1_CCACC(self);
}

}  // extern "C"
