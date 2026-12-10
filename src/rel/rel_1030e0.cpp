// REL unit .text 0x1030E0..0x103140 (carved from auto/tu_10267c).
//
// fn_1_1030E0 tears down a boot object: it calls fn_1_104860 on self, hands
// the two member ranges +0x2C0/+0x2C4 to fn_1_1059CC, and when the byte at
// +0x2FA is set does the same for +0x2B8/+0x2BC and clears it.
//
// Reconstructed from the retail disassembly
// (build/GCNE7D/main_rel/asm/auto/tu_10267c.s); every call's arguments were
// traced in the asm. Names are local placeholders.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;

struct Obj {
    char pad000[0x2B8];
    char field2B8[0x4]; // 0x2B8
    char field2BC[0x4]; // 0x2BC
    char field2C0[0x4]; // 0x2C0
    char field2C4[0x4]; // 0x2C4
    char pad2C8[0x32];
    u8 field2FA; // 0x2FA
};

extern "C" {
void fn_1_104860(Obj* self);
void fn_1_1059CC(Obj* self, void* a, void* b);

void fn_1_1030E0(Obj* self) {
    fn_1_104860(self);
    fn_1_1059CC(self, self->field2C0, self->field2C4);
    if (self->field2FA != 0) {
        fn_1_1059CC(self, self->field2B8, self->field2BC);
        self->field2FA = 0;
    }
}
} // extern "C"
