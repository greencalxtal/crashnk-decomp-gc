// Engine unit .text 0x80090AEC..0x80090BBC: teardown of a holder: calls a
// virtual slot on every element of its list, one on the cached object, then
// releases the cached reference (1 function).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

struct List {
    igU8 _00[8];
    igS32 count;    // 0x08
    igU8 _0C[4];
    void** items;   // 0x10
};

struct Holder {
    igU8 _00[0x0C];
    igObject* ref0C;  // 0x0C
    igS32 index10;    // 0x10
    List* list14;     // 0x14
};

typedef void (*Fn64)(void*);
typedef void (*Fn2F4)(void*, igS32);

extern "C" void fn_80090AEC(Holder* self) {
    if (self->list14 != 0) {
        for (igS32 i = 0; i < self->list14->count; i++) {
            void* item = self->list14->items[i];
            ((Fn64)((void**)*(void**)item)[0x64 / 4])(item);
        }
    }
    if (self->index10 != -1)
        ((Fn2F4)(*(void***)(void*)self->ref0C)[0x2F4 / 4])(self->ref0C, self->index10);
    self->index10 = -1;
    if (self->ref0C != 0)
        self->ref0C->release();
    self->ref0C = 0;
}
