// REL unit .text 0xE1E4C..0xE1E88 (weapons: object constructor).
//
// Stores the argument at +0, the byte 15 at +8 and clears +0xC; the three
// stores at +4 are the inlined base constructors' vtable installs.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0e1e4c.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;

struct Obj {
    void* unk0;       // 0x00
    void* unk4;       // 0x04
    u8 unk8;          // 0x08
    unsigned char pad9[3];
    u32 unkC;         // 0x0C
};

extern "C" {
extern char lbl_1_data_35B8[];
extern char lbl_1_data_35C8[];
extern char lbl_1_data_12788[];

void* fn_1_E1E4C(Obj* self, void* a) {
    self->unk0 = a;
    self->unk4 = lbl_1_data_35B8;
    self->unk4 = lbl_1_data_35C8;
    self->unk8 = 14;
    self->unkC = 0;
    self->unk4 = lbl_1_data_12788;
    return self;
}
}
