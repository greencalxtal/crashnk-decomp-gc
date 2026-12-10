// REL unit .text 0xC699C..0xC6A08 (weapons: create and initialise one entry).
//
// Asks the object's vtable slot 0x1C for a 272-byte entry; when it returns
// one, initialises it with fn_1_C6AD0(entry, self, arg1, arg2) and returns the
// result.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0c699c.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

struct Obj {
    void** vtable;    // 0x00
};

extern "C" void* fn_1_C6AD0(void* entry, void* self, int a, int b);

extern "C" void* fn_1_C699C(Obj* self, int a, int b) {
    void* entry = ((void* (*)(Obj*, int))self->vtable[0x1C / 4])(self, 272);
    if (entry != 0) {
        entry = fn_1_C6AD0(entry, self, a, b);
    }
    return entry;
}
