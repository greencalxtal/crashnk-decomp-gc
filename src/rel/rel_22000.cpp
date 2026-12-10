// REL unit .text 0x22000..0x2203C (carved from auto/tu_021dfc).
//
// fn_1_22000 is a constructor taking self and returning it: it clears the
// two words at +0x6A90/+0x6A94 and calls fn_1_22078 on self.
//
// Reconstructed from the retail disassembly
// (build/GCNE7D/main_rel/asm/auto/tu_021dfc.s); every call's arguments were
// traced in the asm. Names are local placeholders.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

struct Obj {
    char pad000[0x6A90];
    int field6A90; // 0x6A90
    int field6A94; // 0x6A94
};

extern "C" {
void fn_1_22078(void* self);

Obj* fn_1_22000(Obj* self) {
    self->field6A90 = 0;
    self->field6A94 = 0;
    fn_1_22078(self);
    return self;
}
} // extern "C"
