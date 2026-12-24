// Engine unit .text 0x800BD20C..0x800BD24C: fn_800BD20C, calls fn_800C866C on the
// first argument, then the virtual method at +0x4C of the second.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

extern "C" void fn_800C866C(void* self);

extern "C" void fn_800BD20C(void* a, void* b) {
    fn_800C866C(a);
    char* vt = *(char**)b;
    void (*fn)(void*) = *(void (**)(void*))(vt + 0x4C);
    fn(b);
}
