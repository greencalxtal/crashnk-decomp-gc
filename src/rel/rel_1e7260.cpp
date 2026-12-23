// main_rel unit .text 0x1E7260-0x1E72D0
// Ref-counted pointer setter for the member at +0x20.

#include "ig/ig_object.h"

struct Holder1E7260 {
    char _00[0x20];
    igObject* _20;
};

extern "C" void fn_1_1E7260(Holder1E7260* self, igObject* obj) {
    if (obj)
        obj->addRef();
    if (self->_20)
        self->_20->release();
    self->_20 = obj;
}
