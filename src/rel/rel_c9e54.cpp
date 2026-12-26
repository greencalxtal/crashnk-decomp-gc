// REL unit .text 0xC9E54..0xC9E98 (weapons: constructor).
//
// Calls fn_1_C2D88 on the object, installs lbl_1_data_11A98 at +4 and clears
// the word at +0x40.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0c9e54.s).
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
extern char lbl_1_data_11A98;
void fn_1_C2D88(void* self, void* owner, unsigned long flags);

Obj* fn_1_C9E54(Obj* self, void* owner, unsigned long arg) {
    fn_1_C2D88(self, owner, arg);
    self->unk4 = &lbl_1_data_11A98;
    self->unk40 = 0;
    return self;
}
}
