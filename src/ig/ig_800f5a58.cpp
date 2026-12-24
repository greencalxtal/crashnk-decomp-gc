// ig unit .text 0x800F5A58-0x800F5AC8: ref-counted pointer setter for the member at +0x20.

#include "ig/ig_object.h"

struct Holder800F5A58 {
    char _00[0x20];
    igObject* _20;
};

extern "C" void fn_800F5A58(Holder800F5A58* self, igObject* obj) {
    if (obj)
        obj->addRef();
    if (self->_20)
        self->_20->release();
    self->_20 = obj;
}
