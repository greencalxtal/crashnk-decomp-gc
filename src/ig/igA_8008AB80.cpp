// Engine unit .text 0x8008AB80..0x8008ABC0: stores a vector into this object
// and refreshes the derived pointer (1 function).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" void fn_8008AB38(void* self);

struct Owner {
    igU8 _00[0x0C];
    igF32 v[4];     // 0x0C
};

extern "C" void fn_8008AB80(Owner* self, igF32* src) {
    self->v[0] = src[0];
    self->v[1] = src[1];
    self->v[2] = src[2];
    self->v[3] = src[3];
    fn_8008AB38(self);
}
