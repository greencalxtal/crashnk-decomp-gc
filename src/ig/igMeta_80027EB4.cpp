// Engine unit .text 0x80027EB4..0x80027EBC: class registration boilerplate
// (1 functions). The shapes are the macros of include/ig/ig_twins.h; retail
// names of the helpers are unknown, so every function keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

// Out-of-line calls: the small helpers must not be inlined into each other.
#pragma auto_inline off

IG_CONST(fn_80027EB4, 0x2)

extern "C" void fn_80027EBC(igContainer* self) {
    if (self->_0C > self->_08)
        fn_800281F0(self, self->_08, 2);
}
