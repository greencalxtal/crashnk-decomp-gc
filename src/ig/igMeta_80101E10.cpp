// Engine unit .text 0x80101E10..0x80101E98: swap a field for a global reference
// (retail fn_80101E10, 1 function). Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" igObject* lbl_8023F7B8;
extern "C" void fn_800FCDF0(void* self, igU8 flag);

struct S {
    char _00[0x1C];
    igObject* _f;
};

extern "C" void fn_80101E10(S* self, igU8 flag) {
    fn_800FCDF0(self, flag);
    if (flag == 0) {
        igObject* p = lbl_8023F7B8;
        if (p)
            p->addRef();
        if (self->_f)
            self->_f->release();
        self->_f = p;
    }
}
