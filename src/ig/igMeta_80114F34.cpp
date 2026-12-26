// Engine unit .text 0x80114F34..0x80114FBC: swap a field for a global reference
// (retail fn_80114F34, 1 function). Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" igObject* lbl_80240930;
extern "C" void fn_80135F80(void* self, igU8 flag);

struct S {
    char _00[0x1C];
    igObject* _f;
};

extern "C" void fn_80114F34(S* self, igU8 flag) {
    fn_80135F80(self, flag);
    if (flag == 0) {
        igObject* p = lbl_80240930;
        if (p)
            p->addRef();
        if (self->_f)
            self->_f->release();
        self->_f = p;
    }
}
