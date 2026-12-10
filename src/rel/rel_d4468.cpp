// REL unit .text 0xD4468..0xD44D0 (weapons: release two tracked handles).
//
// Clears the word at +0xF4 when it equals the argument, and the one at +0xF0
// after dispatching through vtable slot 0x34 with 0.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0d4468.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned long u32;

struct Obj {
    unsigned char pad0[4];
    void** vtable;    // 0x04
    unsigned char pad8[0xF0 - 8];
    u32 unkF0;        // 0xF0
    u32 unkF4;        // 0xF4
};

extern "C" void fn_1_D4468(Obj* self, u32 arg) {
    if (self->unkF4 == arg) {
        self->unkF4 = 0;
    }
    if (self->unkF0 == arg) {
        void (*fn)(Obj*, int) = (void (*)(Obj*, int))self->vtable[0x34 / 4];
        fn(self, 0);
        self->unkF0 = 0;
    }
}
