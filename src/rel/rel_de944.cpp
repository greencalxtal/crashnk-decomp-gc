// REL unit .text 0xDE944..0xDE990 (weapons: item state helper, whole auto
// unit tu_0de944).
//
// fn_1_DE944 puts the item state at +0xE4 into 3.
// fn_1_DE950 clears +0xD0 and sets +0xE4 = 3 when the argument matches +0xD0;
// when it matches +0xEC it does the same and also clears +0xEC.
//
// Names are retail symbols; only offsets and call targets are read from
// build/GCNE7D/main_rel/asm/auto/tu_0de944.s.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned long u32;

struct ItemStateDE {
    unsigned char pad0[0xD0];
    u32 fD0;                  // 0xD0
    unsigned char padD4[0x10];
    u32 fE4;                  // 0xE4
    u32 fE8;                  // 0xE8
    u32 fEC;                  // 0xEC
};

extern "C" {

void fn_1_DE944(ItemStateDE* self) {
    self->fE4 = 3;
}

void fn_1_DE950(ItemStateDE* self, u32 arg) {
    if (arg == self->fD0) {
        self->fD0 = 0;
        self->fE4 = 3;
    }
    if (arg == self->fEC) {
        self->fD0 = 0;
        self->fE4 = 3;
        self->fEC = 0;
    }
}

}  // extern "C"
