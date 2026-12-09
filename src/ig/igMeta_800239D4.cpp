// Engine unit .text 0x800239D4..0x80023A08 (1 function): container trim helper.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

extern "C" void fn_800239D4(igContainer* self) {
    if (self->_0C > self->_08)
        fn_800281F0(self, self->_08, 4);
}
