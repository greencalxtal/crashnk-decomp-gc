// Engine unit .text 0x80020BE8..0x80020C1C (1 function): container trim helper.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

extern "C" void fn_80020BE8(igContainer* self) {
    if (self->_0C > self->_08)
        fn_800281F0(self, self->_08, 4);
}
