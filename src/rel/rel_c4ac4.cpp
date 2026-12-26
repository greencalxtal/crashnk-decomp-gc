// REL unit .text 0xC4AC4..0xC4B14 (weapons: constructor).
//
// Runs the base constructor, installs lbl_1_data_116C8 then lbl_1_data_116E4
// at +4 and clears the word at +0x40.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0c4ac4.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned long u32;

struct Obj {
    unsigned char pad0[4];
    void* unk4;       // 0x04
    unsigned char pad8[0x40 - 8];
    u32 unk40;        // 0x40
};

extern "C" {
extern char lbl_1_data_116C8;
extern char lbl_1_data_116E4;
void fn_1_C2D88(void*, void*, unsigned long);

Obj* fn_1_C4AC4(Obj* self, void* owner, unsigned long arg) {
    fn_1_C2D88(self, owner, arg);
    self->unk4 = &lbl_1_data_116C8;
    self->unk4 = &lbl_1_data_116E4;
    self->unk40 = 0;
    return self;
}
}
