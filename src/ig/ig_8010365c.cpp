// ig unit .text 0x8010365C-0x8010374C: constructor probe of a 0x24-byte class
// (vtable lbl_80216C90).
#include "ig/ig_object.h"

typedef igRef<igObject> Ref;

struct Probe {
    void* vt;           // 0x00
    igU32 refCount;     // 0x04
    igU8 _08[4];
    Ref _0C;            // 0x0C
    igU8 _10[8];
    Ref _18;            // 0x18
    igU8 _1C[8];
};

extern "C" {
extern char lbl_80216C90[];
void __ct__8igObjectFv(void* self);
void __dl__8igObjectFPv(void* self);
}

extern "C" void* fn_8010365C() {
    Probe* obj = (Probe*)igObject::operator new(0x24, (igMemoryPool*)0);
    if (obj) {
        __ct__8igObjectFv(obj);
        obj->vt = lbl_80216C90;
        obj->_0C._p = 0;
        obj->_18._p = 0;
    }
    /* As retail, the slot is read even when the allocation failed. */
    void* result = *(void**)((char*)obj + lbl_802329D0->_390);
    if (obj) {
        obj->vt = lbl_80216C90;
        obj->_18.~Ref();
        obj->_0C.~Ref();
        __dl__8igObjectFPv(obj);
    }
    return result;
}
