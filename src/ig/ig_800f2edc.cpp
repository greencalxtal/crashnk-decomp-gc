// Engine unit .text 0x800F2EDC..0x800F2F98 (fn_800F2EDC): instance creation that returns the default-value slot and
// destroys the temporary instance.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_twins.h"

extern "C" char lbl_80214728[];

struct Obj2EDC {
    void* vt;
    igU32 rc;
    igU8 pad08[0x8];
    igRef<igObject> _10;
    igU8 pad14[0x4];
};

extern "C" void* fn_800F2EDC() {
    Obj2EDC* obj = (Obj2EDC*)__nw__8igObjectFUlP12igMemoryPool(0x18, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        obj->vt = lbl_80214728;
        obj->_10._p = 0;
    }
    /* Read is unconditional in retail: a null obj reads the low-memory slot. */
    void* result = *(void**)((char*)obj + lbl_802329D0->_390);
    if (obj) {
        obj->vt = lbl_80214728;
        obj->_10.~igRef<igObject>();
        __dl__8igObjectFPv(obj);
    }
    return result;
}
