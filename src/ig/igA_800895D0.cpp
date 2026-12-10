// Engine unit .text 0x800895D0..0x800895E8: initialises a cached pointer from
// its source when it is still empty (1 function).
// Reconstructed from the retail disassembly. Flags: cflags_engine in
// configure.py (GC/2.7).

#include "ig/ig_object.h"

struct Owner {
    igU8 _00[0x10];
    void* source;   // 0x10
    void* cached;   // 0x14
};

extern "C" void fn_800895D0(Owner* self) {
    if (self->cached)
        return;
    self->cached = self->source;
}
