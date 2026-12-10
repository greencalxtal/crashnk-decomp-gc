// REL unit .text 0xDBDF0..0xDBEA4 (weapons: constructor).
//
// Zeroed 3-float block from lbl_1_rodata_15780, fn_1_CFD30 with 0x1D and 1,
// vtable/interface pointers, the saved fifth argument at +0xD0, +0x84 = 0x1F4
// and +0x88 = the argument ? 0x2BF20 : 0x7FFFFFFF.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0dbdf0.s).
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
    u32 unkD0;        // 0xD0
};

extern "C" {
extern float lbl_1_rodata_15780;
extern char lbl_1_data_12244;
void fn_1_CFD30(void* self, void* a, void* b, void* c, float* out, int n, int m);

Obj* fn_1_DBDF0(Obj* self, void* a, void* b, void* c, void* d) {
    float tmp[4] __attribute__((aligned(16)));
    float zero = lbl_1_rodata_15780;
    u32 v;

    tmp[0] = zero;
    tmp[1] = zero;
    tmp[2] = zero;
    fn_1_CFD30(self, a, b, c, tmp, 0x1D, 1);
    self->unk4 = &lbl_1_data_12244;
    self->unk30 = (char*)&lbl_1_data_12244 + 0x10;
    self->unkD0 = (u32)d;
    self->unk24 = 1;
    self->unk84 = 0x1F4;
    v = 0x7FFFFFFF;
    if (self->unkD0 != 0)
        v = 0x2BF20;
    self->unk88 = v;
    return self;
}
}
