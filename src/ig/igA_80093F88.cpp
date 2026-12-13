// Engine unit .text 0x80093F88..0x80093FC8: stores the byte returned by a
// virtual slot of another object (1 function).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

struct Src {
    void** vtable;  // 0x00
};

typedef igU8 (*Fn1B8)(Src*);

struct Dst {
    igU8 _00[0x0C];
    igU8 byte0C;  // 0x0C
};

extern "C" void fn_80093F88(Dst* self, Src* src) {
    self->byte0C = (igU8)((igObjectVtBig0*)src)->v0x1B8();
}
