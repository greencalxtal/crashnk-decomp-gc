// ig unit .text 0x80118494-0x80118598
// Stores a request on the object and, for request kinds 2, 4 and 5, forwards
// it to the helper object created on first use.

#include "ig/ig_object.h"

#define VFN(obj, off) (*(void**)(*(char**)(obj) + (off)))

struct Requester {
    igU8 _00[0x28];
    igS32 _28;
    void* _2C;
    igS32 _30;
    igU8 _34[4];
    igObject* _38;
};

extern "C" {
void* fn_8005A8B4(void* self);
igObject* fn_800D6EAC(void* pool);
}

extern "C" igS32 fn_80118494(Requester* self, igS32 kind, void* data, igS32 size) {
    self->_28 = kind;
    self->_2C = data;
    self->_30 = size;
    if (self->_28 == 4 || self->_28 == 5 || self->_28 == 2) {
        if (!self->_38) {
            igRef<igObject> made(fn_800D6EAC(fn_8005A8B4(self)));
            if (self->_38)
                self->_38->release();
            self->_38 = made._p;
        }
        ((void (*)(void*, void*, igS32, igS32))VFN(self->_38, 0x50))(self->_38, data, 0x20, 0);
    }
    return 1;
}
