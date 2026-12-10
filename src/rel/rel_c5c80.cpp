// REL unit .text 0xC5C80..0xC5CE8 (weapons: constructor).
//
// Runs a base constructor with the constant 47, installs lbl_1_data_117F4 at
// +4, creates the resource lbl_1_data_117E0 through fn_1_68E30 at +0x14 and
// clears +0x50.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0c5c80.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned long u32;

struct Obj {
    unsigned char pad0[4];
    void* unk4;       // 0x04
    unsigned char pad8[0x14 - 8];
    void* unk14;      // 0x14
    unsigned char pad18[0x50 - 0x18];
    u32 unk50;        // 0x50
};

extern "C" {
extern char lbl_1_data_117E0[];
extern char lbl_1_data_117F4[];
extern void* lbl_1_bss_16CB0;
void fn_1_C312C(void* self, int a, int b, int c);
void* fn_1_68E30(void* pool, char* name, int a, int b);

Obj* fn_1_C5C80(Obj* self, int a2, int a3) {
    fn_1_C312C(self, a2, a3, 47);
    self->unk4 = lbl_1_data_117F4;
    self->unk14 = fn_1_68E30(lbl_1_bss_16CB0, lbl_1_data_117E0, 0, 0);
    self->unk50 = 0;
    return self;
}
}
