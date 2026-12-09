// Engine unit .text 0x80090938..0x800909A8: reference-counted pointer setter
// (retail fn_80090938, 1 function). Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

struct S {
    char _00[0xC];
    igObject* _0C;
};

extern "C" void fn_80090938(S* self, igObject* value) {
    if (value)
        value->addRef();
    if (self->_0C)
        self->_0C->release();
    self->_0C = value;
}
