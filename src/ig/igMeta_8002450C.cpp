// Engine unit .text 0x8002450C..0x80024548: element size of a container and
// its trim helper (2 functions). The container keeps the element count at +8
// and the capacity at +12; when the capacity is larger, the storage is
// reallocated to the count. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

// Out-of-line calls: the small helpers must not be inlined into each other.
#pragma auto_inline off

IG_CONST(fn_8002450C, 0x1)

extern "C" void fn_80024514(igContainer* self) {
    if (self->_0C > self->_08)
        fn_800281F0(self, self->_08, 1);
}
