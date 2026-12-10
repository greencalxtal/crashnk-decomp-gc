// REL unit .text 0xD10F0..0xD1130 (weapons: adjustor thunk and constructor).
//
// Stores the argument at +0 and the halfword at +8; the three stores at +4
// are the inlined base constructors' vtable installs (retail keeps all
// three). Clears the word at +0x1C.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0d10f0.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned short u16;
typedef unsigned long u32;

struct Obj {
    void* unk0;       // 0x00
    void* unk4;       // 0x04
    u16 unk8;         // 0x08
    unsigned char padA[0x1C - 0x0A];
    u32 unk1C;        // 0x1C
};

extern "C" {
extern char lbl_1_data_CD54[];
extern char lbl_1_data_CD70[];
extern char lbl_1_data_11E88[];

void fn_1_D1098(void*);

void fn_1_D10F0(char* self) {
    fn_1_D1098(self - 48);
}

void fn_1_D10F8(Obj* self, void* a, u16 b) {
    self->unk0 = a;
    self->unk4 = lbl_1_data_CD70;
    self->unk8 = b;
    self->unk4 = lbl_1_data_CD54;
    self->unk1C = 0;
    self->unk4 = lbl_1_data_11E88;
}
}
