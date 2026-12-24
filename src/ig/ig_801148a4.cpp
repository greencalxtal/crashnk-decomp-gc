// Engine unit .text 0x801148A4..0x80114A84: builds a temporary 0x40-byte
// object, reads its default-value slot and destroys it.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern char lbl_8021DCA8[];
extern char lbl_80218E58[];
void __ct__8igObjectFv(void* self);
}

struct Base {
    void* vt;       // 0x00
    igU32 refCount; // 0x04
    igU8 _08[0x14];
    igRef<igObject> _1C;
    ~Base() { vt = lbl_8021DCA8; }
};
struct Temp : Base {
    igRef<igObject> _20, _24, _28;
    igU8 _2C[8];
    igRef<igObject> _34, _38;
    igU8 _3C[4];
    ~Temp() { vt = lbl_80218E58; }
};

extern "C" void* fn_801148A4() {
    Temp* obj = (Temp*)igObject::operator new(0x40, (igMemoryPool*)0);
    if (obj) {
        __ct__8igObjectFv(obj);
        obj->vt = lbl_8021DCA8;
        obj->_1C._p = 0;
        obj->vt = lbl_80218E58;
        obj->_20._p = 0;
        obj->_24._p = 0;
        obj->_28._p = 0;
        obj->_34._p = 0;
        obj->_38._p = 0;
    }
    void* result = *(void**)((char*)obj + lbl_802329D0->_390);
    if (obj) {
        obj->vt = lbl_80218E58;
        obj->_38.~igRef<igObject>();
        obj->_34.~igRef<igObject>();
        obj->_28.~igRef<igObject>();
        obj->_24.~igRef<igObject>();
        obj->_20.~igRef<igObject>();
        obj->Base::~Base();
        igObject::operator delete(obj);
    }
    return result;
}
