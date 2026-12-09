// Engine unit .text 0x8008E524..0x8008E594: reference-counted pointer setter
// (retail fn_8008E524, 1 function). Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

struct S {
    char _00[0x10];
    igObject* _f;
};

extern "C" void fn_8008E524(S* self, igObject* value) {
    if (value)
        value->addRef();
    if (self->_f)
        self->_f->release();
    self->_f = value;
}
