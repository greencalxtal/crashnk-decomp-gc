// Engine unit .text 0x80096B48..0x80096BB8: reference-counted pointer setter
// (retail fn_80096B48, 1 function). Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

struct S {
    char _00[0xC];
    igObject* _0C;
};

extern "C" void fn_80096B48(S* self, igObject* value) {
    if (value)
        value->addRef();
    if (self->_0C)
        self->_0C->release();
    self->_0C = value;
}
