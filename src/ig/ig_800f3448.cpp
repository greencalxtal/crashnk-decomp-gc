// Engine unit .text 0x800F3448..0x800F3538 (fn_800F3448): instance creation that returns the default-value slot and
// destroys the temporary instance.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_twins.h"

extern "C" char lbl_802148E0[];

struct Obj3448 {
    void* vt;
    igU32 rc;
    igU8 pad08[0x4];
    igRef<igObject> _0C;
    igRef<igObject> _10;
};

extern "C" void* fn_800F3448() {
    Obj3448* obj = (Obj3448*)__nw__8igObjectFUlP12igMemoryPool(0x14, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        obj->vt = lbl_802148E0;
        obj->_0C._p = 0;
        obj->_10._p = 0;
    }
    /* Read is unconditional in retail: a null obj reads the low-memory slot. */
    void* result = *(void**)((char*)obj + lbl_802329D0->_390);
    if (obj) {
        obj->vt = lbl_802148E0;
        obj->_10.~igRef<igObject>();
        obj->_0C.~igRef<igObject>();
        __dl__8igObjectFPv(obj);
    }
    return result;
}
