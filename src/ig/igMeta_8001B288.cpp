// Engine unit .text 0x8001B288..0x8001B2F8: reference-counted field setter
// (1 function). Retail name unknown; it keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).
//
// Adds one reference to the new value, releases the old one at +0x60 and
// stores the new one.

#include "ig/ig_arena.h"

extern "C" void fn_8001B288(igArenaMemoryPool* self, igObject* value) {
    if (value)
        value->addRef();
    if (self->_60)
        self->_60->release();
    self->_60 = value;
}
