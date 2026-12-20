// REL unit .text 0x14AC0..0x14B00 (inside auto/tu_014ac0): initialises the
// four float fields at +8..+0x14 with the shared constants at
// lbl_1_rodata_13E00..13E0C (100, 1.33, 0.7, 1300).
//
// Names are local placeholders: only offsets are verified from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef float f32;

struct Self {
    u8 pad0[8];
    f32 f8;   // 0x08
    f32 fC;   // 0x0C
    f32 f10;  // 0x10
    f32 f14;  // 0x14
};

extern "C" f32 lbl_1_rodata_13E00[];
extern "C" f32 lbl_1_rodata_13E04[];
extern "C" f32 lbl_1_rodata_13E08[];
extern "C" f32 lbl_1_rodata_13E0C[];

extern "C" void fn_1_14AC0(Self* self) {
    self->f8 = lbl_1_rodata_13E00[0];
    self->fC = lbl_1_rodata_13E04[0];
    self->f10 = lbl_1_rodata_13E08[0];
    self->f14 = lbl_1_rodata_13E0C[0];
}
