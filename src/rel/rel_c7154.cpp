// REL unit .text 0xC7154..0xC71B8 (weapons: constructor).
//
// Runs the base constructor, installs lbl_1_data_116C8 then lbl_1_data_118B8
// at +4, copies the float at lbl_1_bss_3ECF0 + 0x0C into +0x40 and clears the
// byte at +0x44.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0c7154.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef float f32;

struct Obj {
    unsigned char pad0[4];
    void* unk4;       // 0x04
    unsigned char pad8[0x40 - 8];
    f32 unk40;        // 0x40
    u8 unk44;         // 0x44
};

extern "C" {
extern char lbl_1_data_116C8;
extern char lbl_1_data_118B8;
extern void* lbl_1_bss_3ECF0;
void fn_1_C2D88(void* self, void* owner, unsigned long flags);

Obj* fn_1_C7154(Obj* self, void* owner, unsigned long arg) {
    fn_1_C2D88(self, owner, arg);
    self->unk4 = &lbl_1_data_116C8;
    self->unk4 = &lbl_1_data_118B8;
    self->unk40 = *(f32*)((char*)lbl_1_bss_3ECF0 + 12);
    self->unk44 = 0;
    return self;
}
}
