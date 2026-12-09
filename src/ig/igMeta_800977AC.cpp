// Engine unit .text 0x800977AC..0x8009781C: reference-counted pointer setter
// (retail fn_800977AC, 1 function). Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

struct S {
    char _00[0xC];
    igObject* _0C;
};

extern "C" void fn_800977AC(S* self, igObject* value) {
    if (value)
        value->addRef();
    if (self->_0C)
        self->_0C->release();
    self->_0C = value;
}
