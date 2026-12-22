// REL unit .text 0xBFE84..0xC009C (weapons: item effect on/off switch, hot
// census function; prefix of auto unit tu_0bfe84, the rest stays auto).
//
// fn_1_BFE84: returns when the owner's +0x8B0 id is -1. When the descriptor
// at +8 has flag 0x10 and +0x10 set it turns the effect on: the sound/effect
// volume is picked from the manager's +0x3C byte and sent through
// fn_1_106EC, the owner's +0x58/+0x5C/+0x60 position is registered with
// fn_1_1032D0 (or created once with fn_1_1031B8 and stored at +0x94), the id
// is saved at +0xA0, three sub-objects get their +0x159 byte set and +0x88 is
// set. Otherwise it turns the effect off: the same three bytes cleared and
// the handle released with fn_1_103308.
//
// Names are retail symbols; offsets and call targets are from
// build/GCNE7D/main_rel/asm/auto/tu_0bfe84.s. Every call's arguments were
// traced in the asm.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed long s32;
typedef unsigned long u32;
typedef float f32;

struct VecBFE {
    f32 x, y, z;
};

struct SubBFE {
    u8 pad0[0x159];
    u8 b159;  // 0x159
};

struct InnerBFE {
    u8 pad0[0x38];
    void* f38;  // 0x38
    u8 pad3C[4];
    void* f40;  // 0x40
    void* f44;  // 0x44
    u8 pad48[0x58 - 0x48];
    f32 x, y, z;  // 0x58
    u8 pad64[0x8B0 - 0x64];
    s32 f8B0;  // 0x8B0
};

struct DescBFE {
    u8 pad0[4];
    u32 f4;  // 0x04
    u8 pad8[0x10 - 8];
    u8 b10;  // 0x10
};

struct SelfBFE {
    u8 pad0[4];
    InnerBFE* f4;  // 0x04
    DescBFE* f8;   // 0x08
    u8 padC[0x88 - 0xC];
    u8 b88;  // 0x88
    u8 pad89[0x94 - 0x89];
    s32 f94;  // 0x94
    u8 pad98[0xA0 - 0x98];
    s32 fA0;  // 0xA0
};

extern "C" {

extern void* lbl_1_bss_84C0;
extern void* lbl_1_bss_4604;
extern void* lbl_1_bss_43CDC;
extern char lbl_1_data_11544[];
extern const f32 lbl_1_rodata_152F0;
extern const f32 lbl_1_rodata_152F4;
extern const f32 lbl_1_rodata_15300;

void fn_1_106EC(void* mgr, s32 id, f32 vol);
u32 fn_1_1031B8(void* mgr, void* data, VecBFE* v, f32 a, f32 b, int c,
               int d);
void fn_1_1032D0(void* mgr, s32 handle, VecBFE* v, f32 a, f32 b, int c);
void fn_1_103308(void* mgr, s32 handle);

static void set159(void* p, u8 v) {
    *(u8*)((char*)*(void**)p + 0x159) = v;
}

void fn_1_BFE84(SelfBFE* self) {
    s32 id = self->f4->f8B0;
    VecBFE v;

    if (id == -1) {
        return;
    }
    if ((self->f8->f4 & 0x8) != 0 && self->f8->b10 != 0) {
        void* mgr = *(void**)&lbl_1_bss_84C0;
        f32 vol;
        if (*(u8*)((char*)*(void**)((char*)mgr + 4) + 0x3C) != 0) {
            vol = lbl_1_rodata_152F0;
        } else {
            vol = lbl_1_rodata_15300;
        }
        fn_1_106EC(*(void**)&lbl_1_bss_4604, id, vol);
        InnerBFE* in = self->f4;
        v.x = in->x;
        v.y = in->y;
        v.z = in->z;
        if (self->f94 != -1) {
            fn_1_1032D0(*(void**)&lbl_1_bss_43CDC, self->f94, &v,
                         lbl_1_rodata_152F4, lbl_1_rodata_152F0, 0);
        } else {
            self->f94 = fn_1_1031B8(*(void**)&lbl_1_bss_43CDC,
                                    lbl_1_data_11544, &v,
                                    lbl_1_rodata_152F4, lbl_1_rodata_152F0,
                                    0, 0);
        }
        self->fA0 = self->f4->f8B0;
        set159(self->f4->f40, 1);
        set159(self->f4->f38, 1);
        set159(self->f4->f44, 1);
        self->b88 = 1;
    } else {
        if (self->b88 == 0) {
            return;
        }
        fn_1_106EC(*(void**)&lbl_1_bss_4604, id, lbl_1_rodata_152F0);
        set159(self->f4->f40, 0);
        set159(self->f4->f38, 0);
        set159(self->f4->f44, 0);
        self->b88 = 0;
        if (self->f94 != -1) {
            fn_1_103308(*(void**)&lbl_1_bss_43CDC, self->f94);
            self->f94 = -1;
        }
    }
}

}  // extern "C"
