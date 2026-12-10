// REL unit .text 0xC98A8..0xC98F8 (weapons: constructor).
//
// Runs a base constructor with the constant 50, installs lbl_1_data_11A68 at
// +4 (and +16 at +0x30) and sets the byte at +0x70 to 0.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0c98a8.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned long u32;

struct Obj {
    unsigned char pad0[4];
    void* unk4;       // 0x04
    unsigned char pad8[0x30 - 8];
    void* unk30;      // 0x30
    unsigned char pad34[0x70 - 0x34];
    u32 unk70;        // 0x70
};

extern "C" {
extern char lbl_1_data_11A68;
void fn_1_C29F8(void* self, int a, int b, int c, int d, int e);

Obj* fn_1_C98A8(Obj* self, int a2, int a3, int a4, int a5) {
    fn_1_C29F8(self, a2, a3, a4, a5, 44);
    self->unk4 = &lbl_1_data_11A68;
    self->unk30 = &lbl_1_data_11A68 + 16;
    self->unk70 = 0;
    return self;
}
}
