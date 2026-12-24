// Engine unit .text 0x800F4364..0x800F4488 (fn_800F4364): instance creation that returns the default-value slot and
// destroys the temporary instance.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_twins.h"

extern "C" char lbl_8021500C[];

struct Obj4364 {
    void* vt;
    igU32 rc;
    igRef<igObject> _08;
    igU8 pad0C[0xC];
    igRef<igObject> _18;
    igU8 pad1C[0x5C];
    igRef<igObject> _78;
    igU8 pad7C[0x1C];
};

extern "C" void* fn_800F4364() {
    Obj4364* obj = (Obj4364*)__nw__8igObjectFUlP12igMemoryPool(0x98, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        obj->vt = lbl_8021500C;
        obj->_08._p = 0;
        obj->_18._p = 0;
        obj->_78._p = 0;
    }
    /* Read is unconditional in retail: a null obj reads the low-memory slot. */
    void* result = *(void**)((char*)obj + lbl_802329D0->_390);
    if (obj) {
        obj->vt = lbl_8021500C;
        obj->_78.~igRef<igObject>();
        obj->_18.~igRef<igObject>();
        obj->_08.~igRef<igObject>();
        __dl__8igObjectFPv(obj);
    }
    return result;
}
