// ig unit .text 0x80108870-0x801089AC
// Creates a temporary 0x40-byte instance, reads the engine default-value slot
// (+0x390) and destroys it.
#include "ig/ig_twins.h"
#include "ig/ig_object.h"

extern "C" char lbl_80217850[], lbl_802177AC[], lbl_80217508[];

struct Obj {
    void* vtable;
    igU32 refCount;
    igRef<igObject> r08;
    igRef<igObject> r0C;
    igRef<igObject> r10;
    ~Obj() { vtable = lbl_80217508; }
    static void operator delete(void* p) { __dl__8igObjectFPv(p); }
};

extern "C" void* fn_80108870() {
    Obj* obj = (Obj*)__nw__8igObjectFUlP12igMemoryPool(0x40, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        obj->vtable = lbl_80217850;
        obj->vtable = lbl_802177AC;
        obj->vtable = lbl_80217508;
        obj->r08._p = 0;
        obj->r0C._p = 0;
        obj->r10._p = 0;
    }
    void* result = *(void**)((igU8*)obj + lbl_802329D0->_390);
    delete obj;
    return result;
}
