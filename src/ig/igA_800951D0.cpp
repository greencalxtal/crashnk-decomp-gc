// Engine unit .text 0x800951D0..0x80095264: resets a state holder: calls a
// virtual slot on its object, releases it and clears the cached index
// (1 function).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

struct Holder {
    igU8 _00[0x0C];
    igS32 state0C;    // 0x0C
    igU8 _10[4];
    igS32 index14;    // 0x14
    igU8 _18[0x40 - 0x18];
    igObject* obj40;  // 0x40
};

typedef void (*FnB0)(igObject*);

extern "C" void fn_800951D0(Holder* self) {
    if (self->state0C != 2) {
        if (self->obj40 != 0 && self->index14 >= 0)
            ((FnB0)(*(void***)self->obj40)[0xB0 / 4])(self->obj40);
        if (self->obj40 != 0)
            self->obj40->release();
        self->obj40 = 0;
        self->index14 = -1;
    }
}
