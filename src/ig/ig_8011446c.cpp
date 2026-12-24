// Engine unit .text 0x8011446C..0x80114590: builds a temporary 0x14-byte
// object with three references, reads its default-value slot and destroys it.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_object.h"

extern "C" char lbl_80218D1C[];
extern "C" void __ct__8igObjectFv(void* self);

struct Temp {
    void* vt;            // 0x00
    igU32 refCount;      // 0x04
    igRef<igObject> _08; // 0x08
    igRef<igObject> _0C; // 0x0C
    igRef<igObject> _10; // 0x10
};

extern "C" void* fn_8011446C() {
    Temp* obj = (Temp*)igObject::operator new(0x14, (igMemoryPool*)0);
    if (obj) {
        __ct__8igObjectFv(obj);
        obj->vt = lbl_80218D1C;
        obj->_08._p = 0;
        obj->_0C._p = 0;
        obj->_10._p = 0;
    }
    void* result = *(void**)((char*)obj + lbl_802329D0->_390);
    if (obj) {
        obj->vt = lbl_80218D1C;
        obj->_10.~igRef<igObject>();
        obj->_0C.~igRef<igObject>();
        obj->_08.~igRef<igObject>();
        igObject::operator delete(obj);
    }
    return result;
}
