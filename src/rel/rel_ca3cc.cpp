// REL unit .text 0xCA3CC..0xCA438 (weapons: create and initialise one entry).
//
// Asks the object's vtable slot 0x1C for a 256-byte entry; when it returns
// one, initialises it with fn_1_CA500(entry, self, arg1, arg2) and returns the
// result.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0ca3cc.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

struct Obj {
    void** vtable;    // 0x00
};

extern "C" void* fn_1_CA500(void* entry, void* self, int a, int b);

extern "C" void* fn_1_CA3CC(Obj* self, int a, int b) {
    void* entry = ((void* (*)(Obj*, int))self->vtable[0x1C / 4])(self, 256);
    if (entry != 0) {
        entry = fn_1_CA500(entry, self, a, b);
    }
    return entry;
}
