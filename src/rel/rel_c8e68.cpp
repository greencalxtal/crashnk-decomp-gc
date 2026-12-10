// REL unit .text 0xC8E68..0xC8EB8 (weapons: constructor).
//
// Runs a base constructor with the constant 50, installs lbl_1_data_119E8 at
// +4 (and +16 at +0x30) and sets the byte at +0x70 to 1.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0c8e68.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;

struct Obj {
    unsigned char pad0[4];
    void* unk4;       // 0x04
    unsigned char pad8[0x30 - 8];
    void* unk30;      // 0x30
    unsigned char pad34[0x70 - 0x34];
    u8 unk70;         // 0x70
};

extern "C" {
extern char lbl_1_data_119E8;
void fn_1_C29F8(void* self, int a, int b, int c, int d, int e);

Obj* fn_1_C8E68(Obj* self, int a2, int a3, int a4, int a5) {
    fn_1_C29F8(self, a2, a3, a4, a5, 50);
    self->unk4 = &lbl_1_data_119E8;
    self->unk30 = &lbl_1_data_119E8 + 16;
    self->unk70 = 1;
    return self;
}
}
