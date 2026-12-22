// Engine unit .text 0x80108748..0x801087B4: flag getter and position-track
// release of a compressed transform sequence.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/igA_801079C0.h"

extern "C" void fn_800590E4(IgRefCounted* obj);

extern "C" u8 fn_80108748(IgSequence* self) { return self->flags; }

extern "C" void fn_80108750(IgSequence* self) {
    self->flags &= ~1;
    IgRefCounted* obj = self->positions;
    if (obj != 0) {
        obj->refCount--;
        if ((obj->refCount & 0x7FFFFF) == 0) {
            fn_800590E4(obj);
        }
    }
    self->positions = 0;
}
