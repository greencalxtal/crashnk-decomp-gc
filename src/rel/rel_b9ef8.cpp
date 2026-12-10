// REL unit .text 0xB9EF8..0xB9F48 (weapons: kind range check then a virtual).
//
// Returns without a call for kind 1..24 or 24..26 (two separate range
// checks in retail), otherwise dispatches through vtable slot 0x34.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0b9ef8.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;

struct Obj {
    u8 pad0[4];
    void** vtable;    // 0x04
};

extern "C" void fn_1_B9EF8(Obj* self, int kind) {
    if (kind >= 1 && kind <= 24) {
        return;
    }
    if (kind >= 24 && kind <= 26) {
        return;
    }
    void (*fn)(Obj*) = (void (*)(Obj*))self->vtable[0x34 / 4];
    fn(self);
}
