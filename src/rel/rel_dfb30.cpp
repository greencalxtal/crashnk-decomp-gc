// REL unit .text 0xDFB30..0xDFBBC (weapons: constructor).
//
// Zeroed 3-float block from lbl_1_rodata_157E8, fn_1_CFD30 with 0x1F and 0,
// then the vtable/interface pointers, the saved fifth argument at +0xD0 and
// the flag at +0x24.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0dfb30.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;

struct Obj {
    unsigned char pad0[4];
    void* unk4;       // 0x04
    unsigned char pad8[0x24 - 8];
    u8 unk24;         // 0x24
    unsigned char pad25[0x30 - 0x25];
    void* unk30;      // 0x30
    unsigned char pad34[0xD0 - 0x34];
    void* unkD0;      // 0xD0
};

extern "C" {
extern float lbl_1_rodata_157E8;
extern char lbl_1_data_12520;
void fn_1_CFD30(void* self, void* a, void* b, void* c, float* out, int n, int m);

Obj* fn_1_DFB30(Obj* self, void* a, void* b, void* c, void* d) {
    float tmp[4] __attribute__((aligned(16)));
    float zero = lbl_1_rodata_157E8;

    tmp[0] = zero;
    tmp[1] = zero;
    tmp[2] = zero;
    fn_1_CFD30(self, a, b, c, tmp, 0x1F, 0);
    self->unk4 = &lbl_1_data_12520;
    self->unk30 = (char*)&lbl_1_data_12520 + 0x10;
    self->unkD0 = d;
    self->unk24 = 1;
    return self;
}
}
