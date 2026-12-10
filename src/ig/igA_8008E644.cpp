// Engine unit .text 0x8008E644..0x8008E668: element accessor of a container
// held at +0x20 (1 function).
// Reconstructed from the retail disassembly. Flags: cflags_engine in
// configure.py (GC/2.7).

#include "ig/ig_object.h"

struct Container {
    igU8 _00[0x10];
    void** items;   // 0x10
};

struct Owner {
    igU8 _00[0x20];
    Container* p20; // 0x20
};

extern "C" void* fn_8008E644(Owner* self, igS32 index) {
    Container* c = self->p20;
    if (!c)
        return 0;
    return c->items[index];
}
