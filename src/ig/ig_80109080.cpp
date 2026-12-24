// ig unit .text 0x80109080-0x80109210
// Creates a temporary 0x50-byte instance, reads the engine default-value slot
// (+0x390) and destroys it.
#include "ig/ig_twins.h"
#include "ig/ig_object.h"

extern "C" char lbl_80217850[], lbl_802177AC[], lbl_80217508[], lbl_802178D0[];

struct Base {
    void* vtable;
    igU32 refCount;
    igRef<igObject> r08;
    igRef<igObject> r0C;
    igRef<igObject> r10;
    ~Base() { vtable = lbl_80217508; }
};
struct Obj : Base {
    igU8 _14[0x40 - 0x14];
    igRef<igObject> r40;
    ~Obj() { vtable = lbl_802178D0; }
    static void operator delete(void* p) { __dl__8igObjectFPv(p); }
};

extern "C" void* fn_80109080() {
    Obj* obj = (Obj*)__nw__8igObjectFUlP12igMemoryPool(0x50, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        obj->vtable = lbl_80217850;
        obj->vtable = lbl_802177AC;
        obj->vtable = lbl_80217508;
        obj->r08._p = 0;
        obj->r0C._p = 0;
        obj->r10._p = 0;
        obj->vtable = lbl_802178D0;
        obj->r40._p = 0;
    }
    void* result = *(void**)((igU8*)obj + lbl_802329D0->_390);
    delete obj;
    return result;
}
