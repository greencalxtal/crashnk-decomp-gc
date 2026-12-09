// Engine unit .text 0x8009F94C..0x8009F9BC: reference-counted pointer setter
// (retail fn_8009F94C, 1 function). Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

struct S {
    char _00[0x28];
    igObject* _f;
};

extern "C" void fn_8009F94C(S* self, igObject* value) {
    if (value)
        value->addRef();
    if (self->_f)
        self->_f->release();
    self->_f = value;
}
