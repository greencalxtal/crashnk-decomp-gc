// REL unit .text 0xD4EA0..0xD4F20 (weapons: constructor).
//
// Builds a zeroed 3-float block from lbl_1_rodata_156E0 and hands it to
// fn_1_CFD30 with 0x1C and 0, then installs the two vtable/interface pointers
// and sets the byte at +0x24.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0d4ea0.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;

struct Obj {
    unsigned char pad0[4];
    void* unk4;       // 0x04
    unsigned char pad8[0x24 - 8];
    u8 unk24;         // 0x24
    unsigned char pad25[0x30 - 0x25];
    void* unk30;      // 0x30
};

extern "C" {
extern float lbl_1_rodata_156E0;
extern char lbl_1_data_12120;
void fn_1_CFD30(void* self, void* a, void* b, void* c, float* out, int n, int m);

Obj* fn_1_D4EA0(Obj* self, void* a, void* b, void* c) {
    float tmp[4] __attribute__((aligned(16)));
    float zero = lbl_1_rodata_156E0;

    tmp[0] = zero;
    tmp[1] = zero;
    tmp[2] = zero;
    fn_1_CFD30(self, a, b, c, tmp, 0x1C, 0);
    self->unk4 = &lbl_1_data_12120;
    self->unk30 = (char*)&lbl_1_data_12120 + 0x10;
    self->unk24 = 1;
    return self;
}
}
