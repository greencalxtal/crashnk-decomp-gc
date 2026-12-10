// REL unit .text 0xCABF8..0xCAC74 (weapons: constructor).
//
// Runs a base constructor with the constant 45, installs lbl_1_data_11764
// then lbl_1_data_11B3C at +4 and creates the resource lbl_1_data_11B30 at
// +0x14.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0cabf8.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

struct Obj {
    unsigned char pad0[4];
    void* unk4;       // 0x04
    unsigned char pad8[0x14 - 8];
    void* unk14;      // 0x14
};

extern "C" {
extern char lbl_1_data_11764;
extern char lbl_1_data_11B30[];
extern char lbl_1_data_11B3C;
extern void* lbl_1_bss_16CB0;
void fn_1_C312C(void* self, int a, int b, int c);
void* fn_1_68E30(void* pool, char* name, int a, int b);

Obj* fn_1_CABF8(Obj* self, int a2, int a3) {
    fn_1_C312C(self, a2, a3, 45);
    self->unk4 = &lbl_1_data_11764;
    self->unk4 = &lbl_1_data_11B3C;
    self->unk14 = fn_1_68E30(lbl_1_bss_16CB0, lbl_1_data_11B30, 0, 0);
    return self;
}
}
