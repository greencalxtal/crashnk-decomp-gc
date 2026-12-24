// Engine unit .text 0x800EC798..0x800EC8BC (fn_800EC798): instance creation of
// igAnimationBinding that returns the default-value slot and destroys the temporary instance.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_twins.h"

extern "C" char lbl_802136E8[];

struct Binding {
    void* vt;
    igU32 rc;
    igRef<igObject> _08;
    igU8 pad0C[0x8];
    igRef<igObject> _14;
    igRef<igObject> _18;
};

extern "C" void* fn_800EC798() {
    Binding* obj = (Binding*)__nw__8igObjectFUlP12igMemoryPool(0x1C, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        obj->vt = lbl_802136E8;
        obj->_08._p = 0;
        obj->_14._p = 0;
        obj->_18._p = 0;
    }
    /* Read is unconditional in retail: a null obj reads the low-memory slot. */
    void* result = *(void**)((char*)obj + lbl_802329D0->_390);
    if (obj) {
        obj->vt = lbl_802136E8;
        obj->_18.~igRef<igObject>();
        obj->_14.~igRef<igObject>();
        obj->_08.~igRef<igObject>();
        __dl__8igObjectFPv(obj);
    }
    return result;
}
