// REL unit .text 0xD3990..0xD3A54 (weapons: constructor).
//
// Zeroed 3-float block from lbl_1_rodata_15670, fn_1_CFD30 with 0x29 and 6,
// vtable/interface pointers, the saved fifth argument at +0xF0, the 0xE0
// floats from lbl_1_rodata_15674 and the 0x84/0x88 pair (0x5DC, 0x2BF20).
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0d3990.s).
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
    unsigned char pad34[0x84 - 0x34];
    u32 unk84;        // 0x84
    u32 unk88;        // 0x88
    unsigned char pad8c[0xD0 - 0x8C];
    u8 unkD0;         // 0xD0
    u8 unkD1;         // 0xD1
    unsigned char padD2[0xE0 - 0xD2];
    float fE0;        // 0xE0
    float fE4;        // 0xE4
    float fE8;        // 0xE8
    u8 padEC[4];
    u32 unkF0;        // 0xF0
    u32 unkF4;        // 0xF4
};

extern "C" {
extern float lbl_1_rodata_15670;
extern float lbl_1_rodata_15674;
extern char lbl_1_data_12088;
void fn_1_CFD30(void* self, void* a, void* b, void* c, float* out, int n, int m);

Obj* fn_1_D3990(Obj* self, void* a, void* b, void* c, void* d) {
    float tmp[4] __attribute__((aligned(16)));
    float zero = lbl_1_rodata_15670;

    tmp[0] = zero;
    tmp[1] = zero;
    tmp[2] = zero;
    fn_1_CFD30(self, a, b, c, tmp, 0x29, 6);
    self->unk4 = &lbl_1_data_12088;
    self->unk30 = (char*)&lbl_1_data_12088 + 0x10;
    self->unkD0 = 0;
    self->unkD1 = 0;
    self->fE0 = lbl_1_rodata_15674;
    self->fE4 = lbl_1_rodata_15674;
    self->fE8 = lbl_1_rodata_15674;
    self->unkF0 = (u32)d;
    self->unkF4 = 0;
    self->unk24 = 1;
    self->unk84 = 0x5DC;
    self->unk88 = 0x2BF20;
    return self;
}
}
