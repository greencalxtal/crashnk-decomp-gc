// REL unit .text 0xCBBD4..0xCBCD4 (weapons: item activation wrapper, suffix
// of auto unit tu_0cb7cc; the rest stays auto).
//
// fn_1_CBBD4(self, a, b, c): when c is set it forwards to fn_1_CB7CC(self, a,
// c). Otherwise, when b is set and +0xA8 is set, it notifies
// lbl_1_bss_7178, lazily seeds the two effect scales at lbl_1_bss_33A80
// (+0x3B0 from rodata_154F4, +0x3B8 from rodata_15520), and starts the effect
// on a+0x78 with callback fn_1_CAD14, self as context and the three floats.
// When +0xA8 is clear and the +0xAC state is 2 or 3 it calls fn_1_579A8(a,
// self+0x3C).
//
// Names are retail symbols; offsets and call targets are from
// build/GCNE7D/main_rel/asm/auto/tu_0cb7cc.s. Every call's arguments were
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

struct SelfCBB {
    u8 pad0[0x3C];
    s32 f3C;  // 0x3C
    u8 pad40[0xA8 - 0x40];
    u8 bA8;  // 0xA8
    u8 padA9[0xAC - 0xA9];
    s32 fAC;  // 0xAC
};

struct ArgCBB {
    u8 pad0[0x78];
    void* f78;  // 0x78
};

struct BssCBB {
    u8 pad0[0x3B0];
    f32 f3B0;  // 0x3B0
    u8 b3B4;   // 0x3B4
    u8 pad3B5[0x3B8 - 0x3B5];
    f32 f3B8;  // 0x3B8
    u8 b3BC;   // 0x3BC
};

extern "C" {

extern BssCBB lbl_1_bss_33A80;
extern void* lbl_1_bss_7178;
extern const f32 lbl_1_rodata_154EC;
extern const f32 lbl_1_rodata_154F4;
extern const f32 lbl_1_rodata_15520;

void fn_1_CB7CC(SelfCBB* self, void* a, u8 c);
void fn_1_20A68(void* p);
void fn_1_94390(void* a, void* cb, void* ctx, f32 f1, f32 f2, f32 f3);
void fn_1_579A8(void* a, s32 b);
void fn_1_CAD14(void);

void fn_1_CBBD4(SelfCBB* self, ArgCBB* a, u8 b, u8 c) {
    if (c != 0) {
        fn_1_CB7CC(self, a, c);
        return;
    }
    if (b == 0) {
        return;
    }
    if (self->bA8 != 0) {
        fn_1_20A68(*(void**)&lbl_1_bss_7178);
        if (lbl_1_bss_33A80.b3B4 == 0) {
            lbl_1_bss_33A80.f3B0 = lbl_1_rodata_154F4;
            lbl_1_bss_33A80.b3B4 = 1;
        }
        if (lbl_1_bss_33A80.b3BC == 0) {
            lbl_1_bss_33A80.f3B8 = lbl_1_rodata_15520;
            lbl_1_bss_33A80.b3BC = 1;
        }
        fn_1_94390(a->f78, (void*)fn_1_CAD14, self, lbl_1_bss_33A80.f3B0,
                   lbl_1_bss_33A80.f3B8, lbl_1_rodata_154EC);
    } else if (self->fAC == 3 || self->fAC == 2) {
        fn_1_579A8(a, self->f3C);
    }
}

}  // extern "C"
