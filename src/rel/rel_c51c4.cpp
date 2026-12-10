// REL unit .text 0xC51C4..0xC522C (weapons: constructor).
//
// Runs a base constructor with the float lbl_1_rodata_15400 and the constant
// 47, installs lbl_1_data_11790 at +4 (and +16 at +0x30), stores the last
// argument at +0x70 and clears +0x74.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0c51c4.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned long u32;
typedef float f32;

struct Obj {
    unsigned char pad0[4];
    void* unk4;       // 0x04
    unsigned char pad8[0x30 - 8];
    void* unk30;      // 0x30
    unsigned char pad34[0x70 - 0x34];
    u32 unk70;        // 0x70
    u32 unk74;        // 0x74
};

extern "C" {
extern f32 lbl_1_rodata_15400;
extern char lbl_1_data_11790;
void fn_1_C28D8(void* self, int a, int b, int c, int d, f32 e);

Obj* fn_1_C51C4(Obj* self, int a2, int a3, int a4, int a5) {
    fn_1_C28D8(self, a2, a3, a4, 47, lbl_1_rodata_15400);
    self->unk4 = &lbl_1_data_11790;
    self->unk30 = &lbl_1_data_11790 + 16;
    self->unk70 = a5;
    self->unk74 = 0;
    return self;
}
}
