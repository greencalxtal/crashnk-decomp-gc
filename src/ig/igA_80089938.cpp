// Engine unit .text 0x80089938..0x80089950: initialises a cached pointer from
// its source when it is still empty (1 function).
// Reconstructed from the retail disassembly. Flags: cflags_engine in
// configure.py (GC/2.7).

#include "ig/ig_object.h"

struct Owner {
    igU8 _00[0x14];
    void* source;   // 0x14
    void* cached;   // 0x18
};

extern "C" void fn_80089938(Owner* self) {
    if (self->cached)
        return;
    self->cached = self->source;
}
