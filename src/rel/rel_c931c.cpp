// REL unit .text 0xC931C..0xC9360 (weapons: constructor).
//
// Runs the base constructor, installs lbl_1_data_11A18 at +4 and clears the
// byte at +0x40, returning self.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0c931c.s).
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
    unsigned char pad8[0x40 - 8];
    u8 unk40;         // 0x40
};

extern "C" {
extern char lbl_1_data_11A18[];
void fn_1_C2D88(void*, void*, unsigned short);

Obj* fn_1_C931C(Obj* self, void* owner, unsigned short flags) {
    fn_1_C2D88(self, owner, flags);
    self->unk4 = lbl_1_data_11A18;
    self->unk40 = 0;
    return self;
}
}
