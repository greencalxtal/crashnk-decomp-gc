// Engine unit .text 0x80094800..0x80094840: stores the word returned by a
// virtual slot of another object (1 function).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

struct Src {
    void** vtable;  // 0x00
};

typedef igS32 (*Fn23C)(Src*);

struct Dst {
    igU8 _00[0x0C];
    igS32 word0C;  // 0x0C
};

extern "C" void fn_80094800(Dst* self, Src* src) {
    self->word0C = (igS32)((igObjectVtBig0*)src)->v0x23C();
}
