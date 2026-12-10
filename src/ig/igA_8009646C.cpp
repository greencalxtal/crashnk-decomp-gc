// Engine unit .text 0x8009646C..0x80096498: three-word member setter and
// getter (2 functions).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

struct Triple {
    igU8 _00[0x1C];
    igS32 w1C;  // 0x1C
    igS32 w20;  // 0x20
    igS32 w24;  // 0x24
};

extern "C" void fn_8009646C(Triple* self, igS32 a, igS32 b, igS32 c) {
    self->w1C = a;
    self->w20 = b;
    self->w24 = c;
}

extern "C" void fn_8009647C(Triple* self, igS32* a, igS32* b, igS32* c) {
    *a = self->w1C;
    *b = self->w20;
    *c = self->w24;
}
