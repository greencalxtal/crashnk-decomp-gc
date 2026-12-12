// REL unit .text 0xCA500..0xCA5D0 (weapons: constructors).
//
// fn_1_CA500 runs the base constructor fn_1_C3828 with 0x2D and the +0x30
// float of the singleton at lbl_1_bss_3ECF0, then installs the vtable and
// interface pointer; fn_1_CA558 does the same through fn_1_C3974 and also
// copies the singleton's +0x38/+0x3C floats to +0x74/+0x7C.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0ca500.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

struct Sub {
    unsigned char pad0[0x30];
    float f30;        // 0x30
    unsigned char pad34[0x38 - 0x34];
    float f38;        // 0x38
    float f3C;        // 0x3C
};

struct Obj {
    unsigned char pad0[4];
    void* unk4;       // 0x04
    unsigned char pad8[0x30 - 8];
    void* unk30;      // 0x30
    unsigned char pad34[0x74 - 0x34];
    float f74;        // 0x74
    unsigned char pad78[0x7C - 0x78];
    float f7C;        // 0x7C
};

extern "C" {
extern char lbl_1_bss_3ECF0;
extern char lbl_1_data_11AE0;
void fn_1_C3828(void* self, void* a, void* b, void* c, int n, void* sub, float f);
void fn_1_C3974(void* self, void* a, void* b, void* c, void* d, int n, float f);

Obj* fn_1_CA500(Obj* self, void* a, void* b, void* c) {
    Sub* sub = *(Sub**)&lbl_1_bss_3ECF0;

    fn_1_C3828(self, a, b, c, 0x2D, sub, sub->f30);
    self->unk4 = &lbl_1_data_11AE0;
    self->unk30 = (char*)&lbl_1_data_11AE0 + 0x10;
    return self;
}

Obj* fn_1_CA558(Obj* self, void* a, void* b, void* c, void* d) {
    Sub* sub = *(Sub**)&lbl_1_bss_3ECF0;

    fn_1_C3974(self, a, b, c, d, 0x2D, sub->f30);
    self->unk4 = &lbl_1_data_11AE0;
    self->unk30 = (char*)&lbl_1_data_11AE0 + 0x10;
    self->f74 = (*(Sub**)&lbl_1_bss_3ECF0)->f38;
    self->f7C = (*(Sub**)&lbl_1_bss_3ECF0)->f3C;
    return self;
}
}
