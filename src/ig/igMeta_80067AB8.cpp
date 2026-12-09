// Engine unit .text 0x80067AB8..0x80067B28: reference-counted pointer setter
// (retail fn_80067AB8, 1 function). Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

struct S {
    char _00[0x28];
    igObject* _f;
};

extern "C" void fn_80067AB8(S* self, igObject* value) {
    if (value)
        value->addRef();
    if (self->_f)
        self->_f->release();
    self->_f = value;
}
