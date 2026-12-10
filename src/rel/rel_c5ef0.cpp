// REL unit .text 0xC5EF0..0xC5F68 (weapons: constructor with a clamped id).
//
// Runs a base constructor with the global float at lbl_1_bss_3ECF0 + 0x90
// and the constant 42, installs lbl_1_data_11808 at +4 (and +16 at +0x30) and
// stores the last argument at +0x70, clamped to 0 when it is outside 0..2.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0c5ef0.s).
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
};

extern "C" {
extern char lbl_1_data_11808;
extern void* lbl_1_bss_3ECF0;
void fn_1_C28D8(void* self, int a, int b, int c, int d, f32 e);

Obj* fn_1_C5EF0(Obj* self, int a2, int a3, int a4, int a5) {
    void* g = lbl_1_bss_3ECF0;
    fn_1_C28D8(self, a2, a3, a4, 42, *(f32*)((char*)g + 144));
    self->unk4 = &lbl_1_data_11808;
    self->unk30 = &lbl_1_data_11808 + 16;
    if (a5 >= 3 || a5 < 0) {
        a5 = 0;
    }
    self->unk70 = a5;
    return self;
}
}
