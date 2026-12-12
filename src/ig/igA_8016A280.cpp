// Engine unit .text 0x8016A280..0x8016A3A0: swap the elements of one object
// list into another, keeping the reference counts, then notify every element.
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): the holder/dest reloads,
// the unsigned count loop tests and the reference-count sequence are the
// retail ones; only the callee-saved rotation of self/i/offset differs
// (retail r29/r30/r28, here r30/r28/r29; item, dest and count agree).

#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

struct ObjList {
    igU8 _00[8];
    igS32 count;      // 0x08
    igU8 _0C[4];
    igObject** data;  // 0x10
};

struct Holder {
    igU8 _00[8];
    ObjList* list;  // 0x08
};

struct Self {
    igU8 _00[8];
    Holder* holder;  // 0x08
    ObjList* dest;    // 0x0C
};

extern "C" void fn_8005BAB8(ObjList* list, igS32 count);

extern "C" void fn_8016A280(Self* self) {
    igU32 count = self->holder->list->count;

    fn_8005BAB8(self->dest, count);

    for (igS32 i = 0; i < count; i++) {
        igObject* item = self->holder->list->data[i];
        ObjList* dest = self->dest;
        if (item != 0)
            item->addRef();
        igObject* old = dest->data[i];
        if (old != 0)
            old->release();
        if (dest->count != 0 && i >= 0 && i < dest->count)
            dest->data[i] = item;
    }

    for (igS32 i = 0; i < count; i++) {
        igObject* o = self->dest->data[i];
        ((igObjectVt0*)o)->v0x068();
    }

    fn_8005BAB8(self->dest, 0);
}
