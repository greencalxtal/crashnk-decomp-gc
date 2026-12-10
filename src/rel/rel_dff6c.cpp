// REL unit .text 0xDFF6C..0xDFFB4 (weapons: constructor).
//
// Runs fn_1_D10F8 on the object, installs lbl_1_data_12568 at +4 and clears
// the word at +0x90.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0dff6c.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned long u32;

struct Obj {
    unsigned char pad0[4];
    void* unk4;       // 0x04
    unsigned char pad8[0x90 - 8];
    u32 unk90;        // 0x90
};

extern "C" {
extern char lbl_1_data_12568;
void fn_1_D10F8(void* self, void* a, unsigned short b);

Obj* fn_1_DFF6C(Obj* self, void* a, unsigned short b) {
    fn_1_D10F8(self, a, b);
    self->unk4 = &lbl_1_data_12568;
    self->unk90 = 0;
    return self;
}
}
