// REL unit .text 0xBD764..0xBD7B0 (weapons: adjustor thunk and constructor).
//
// fn_1_BD764 tail calls fn_1_BD694 with `this - 0x30`; fn_1_BD76C runs the
// base constructor, installs lbl_1_data_113E8 at +4 and clears the byte at
// +0x70, returning self.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0bd764.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;

struct Obj {
    u8 pad0[4];
    void* unk4;       // 0x04
    u8 pad8[0x70 - 8];
    u8 unk70;         // 0x70
};

extern "C" {
extern char lbl_1_data_113E8[];
void fn_1_BD694(void*, void*);
void fn_1_B8E24(void*, void*, void*);

void fn_1_BD764(char* self, void* a2) {
    fn_1_BD694(self - 48, a2);
}

Obj* fn_1_BD76C(Obj* self, void* a2, void* a3) {
    fn_1_B8E24(self, a2, a3);
    self->unk4 = lbl_1_data_113E8;
    self->unk70 = 0;
    return self;
}
}
