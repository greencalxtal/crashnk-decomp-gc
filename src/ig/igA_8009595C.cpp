// Engine unit .text 0x8009595C..0x800959DC: resets a state holder: calls a
// virtual slot on its object, releases it and clears the cached index
// (1 function).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

struct Holder {
    igU8 _00[0x0C];
    igS32 index0C;   // 0x0C
    igObject* obj10; // 0x10
};

typedef void (*Fn2F4)(igObject*);

extern "C" void fn_8009595C(Holder* self) {
    if (self->index0C != -1) {
        igObject* obj = self->obj10;
        ((Fn2F4)(*(void***)obj)[0x2F4 / 4])(obj);
    }
    self->index0C = -1;
    if (self->obj10 != 0)
        self->obj10->release();
    self->obj10 = 0;
}
