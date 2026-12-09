// Engine unit .text 0x80135F80..0x80136008: swap a field for a global reference
// (retail fn_80135F80, 1 function). Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" igObject* lbl_802424B8;
extern "C" void fn_80058A38();

struct S {
    char _00[0x1C];
    igObject* _f;
};

extern "C" void fn_80135F80(S* self, igU8 flag) {
    fn_80058A38();
    if (flag == 0) {
        igObject* p = lbl_802424B8;
        if (p)
            p->addRef();
        if (self->_f)
            self->_f->release();
        self->_f = p;
    }
}
