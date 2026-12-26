// REL unit .text 0xC7D8C..0xC7DE8 (weapons: constructor).
//
// Runs the base constructor, installs lbl_1_data_116C8 then lbl_1_data_11930
// at +4 and copies the float at lbl_1_bss_3ECF0 + 0x50 into +0x40.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0c7d8c.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef float f32;

struct Obj {
    unsigned char pad0[4];
    void* unk4;       // 0x04
    unsigned char pad8[0x40 - 8];
    f32 unk40;        // 0x40
};

extern "C" {
extern char lbl_1_data_116C8;
extern char lbl_1_data_11930;
extern void* lbl_1_bss_3ECF0;
void fn_1_C2D88(void*, void*, unsigned short);

Obj* fn_1_C7D8C(Obj* self, void* owner, unsigned short flags) {
    fn_1_C2D88(self, owner, flags);
    self->unk4 = &lbl_1_data_116C8;
    self->unk4 = &lbl_1_data_11930;
    self->unk40 = *(f32*)((char*)lbl_1_bss_3ECF0 + 80);
    return self;
}
}
