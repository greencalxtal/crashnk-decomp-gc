// REL unit .text 0xDC708..0xDC770 (weapons: one constructor, carved from
// auto/tu_0dc708; the large fn_1_DC770 and the tail stay in the auto unit).
//
// fn_1_DC708 runs fn_1_CF99C(self, a2, a3, 0x1E), installs the
// lbl_1_data_123C0 vtable at +0x4 and clears/seeds the fields: +0x14, +0x18
// and +0x1C zero, +0x20 and +0x28 from 15788, +0x24 = -1.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0dc708.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;
typedef float f32;

struct SelfD {
    u8 pad0[4];
    void* f4;      // 0x04
    u8 pad8[0x14 - 0x08];
    u32 f14;       // 0x14
    u32 f18;       // 0x18
    u8 b1C;        // 0x1C
    u8 pad1D[3];
    f32 f20;       // 0x20
    s32 f24;       // 0x24
    f32 f28;       // 0x28
};

extern "C" {
extern char lbl_1_data_123C0[];
extern f32 lbl_1_rodata_15788;

void fn_1_CF99C(void* self, void* a2, void* a3, s32 a4);

void* fn_1_DC708(SelfD* self, void* a2, void* a3) {
    fn_1_CF99C(self, a2, a3, 0x1E);
    self->f4 = lbl_1_data_123C0;
    self->f18 = 0;
    self->b1C = 0;
    self->f20 = lbl_1_rodata_15788;
    self->f24 = -1;
    self->f28 = lbl_1_rodata_15788;
    self->f14 = 0;
    return self;
}
}
