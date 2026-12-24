// Engine unit .text 0x800F045C..0x800F0628 (fn_800F045C): instance creation that
// returns the default-value slot and destroys the temporary instance.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_twins.h"

extern "C" char lbl_80213808[];
extern "C" char lbl_80213E78[];
extern "C" char __vt__13igNamedObject[];

struct Obj045C {
    void* vt;
    igU32 rc;
    igStringRef name;
    igRef<igObject> _0C;
    igRef<igObject> _10;
    igRef<igObject> _14;
    igRef<igObject> _18;
    igU8 pad1C[0x24];
};

extern "C" void* fn_800F045C() {
    Obj045C* obj = (Obj045C*)__nw__8igObjectFUlP12igMemoryPool(0x40, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        obj->vt = __vt__13igNamedObject;
        obj->name._p = 0;
        obj->vt = lbl_80213E78;
        obj->_0C._p = 0;
        obj->vt = lbl_80213808;
        obj->_10._p = 0;
        obj->_14._p = 0;
        obj->_18._p = 0;
    }
    /* Read is unconditional in retail: a null obj reads the low-memory slot. */
    void* result = *(void**)((char*)obj + lbl_802329D0->_390);
    if (obj) {
        obj->vt = lbl_80213808;
        obj->_18.~igRef<igObject>();
        obj->_14.~igRef<igObject>();
        obj->_10.~igRef<igObject>();
        if (obj) {
            obj->vt = lbl_80213E78;
            obj->_0C.~igRef<igObject>();
            if (obj) {
                obj->vt = __vt__13igNamedObject;
                obj->name.~igStringRef();
            }
        }
        __dl__8igObjectFPv(obj);
    }
    return result;
}
