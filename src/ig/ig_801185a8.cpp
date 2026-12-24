// ig unit .text 0x801185A8-0x80118608
// Forwarders to the helper object at +0x38. 64-bit return: the callee's
// r3:r4 passes through (vf 0x5c is read as a 64-bit key by its callers).

#include "ig/ig_object.h"

struct Helper : igObject {
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual igU64 key();    /* vtable +0x5C */
    virtual void vf60();    /* vtable +0x60 */
};

struct Requester {
    igU8 _00[0x38];
    Helper* _38;
};

extern "C" igU64 fn_801185A8(Requester* self) {
    return self->_38->key();
}

extern "C" void fn_801185D8(Requester* self) {
    self->_38->vf60();
}
