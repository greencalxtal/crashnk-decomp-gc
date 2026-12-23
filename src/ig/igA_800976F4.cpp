// Engine unit .text 0x800976F4..0x8009777C: resets a holder: calls a virtual
// slot on its object, releases it and clears the cached index (1 function).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

struct Holder {
    igU8 _00[0x0C];
    igObject* obj0C; // 0x0C
    igU8 _10[0x14];
    igS32 index24;   // 0x24
};

typedef void (*Fn1FC)(igObject*, igS32);

extern "C" void fn_800976F4(Holder* self) {
    if (self->index24 != -1) {
        if (self->obj0C != 0)
            ((Fn1FC)(*(void***)self->obj0C)[0x1FC / 4])(self->obj0C, self->index24);
    }
    self->index24 = -1;
    if (self->obj0C != 0)
        self->obj0C->release();
    self->obj0C = 0;
}
