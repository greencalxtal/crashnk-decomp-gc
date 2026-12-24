// Engine unit .text 0x800F3A90..0x800F3C3C (fn_800F3A90): instance creation that returns the default-value slot and
// destroys the temporary instance.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_twins.h"

extern "C" char lbl_80214B30[];
extern "C" char __vt__13igNamedObject[];

struct Obj3A90 {
    void* vt;
    igU32 rc;
    igStringRef name;
    igU8 pad0C[0x4];
    igRef<igObject> _10;
    igRef<igObject> _14;
    igRef<igObject> _18;
    igU8 pad1C[0x1C];
    igRef<igObject> _38;
    igU8 pad3C[0x4];
};

extern "C" void* fn_800F3A90() {
    Obj3A90* obj = (Obj3A90*)__nw__8igObjectFUlP12igMemoryPool(0x40, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        obj->vt = __vt__13igNamedObject;
        obj->name._p = 0;
        obj->vt = lbl_80214B30;
        obj->_10._p = 0;
        obj->_14._p = 0;
        obj->_18._p = 0;
        obj->_38._p = 0;
    }
    /* Read is unconditional in retail: a null obj reads the low-memory slot. */
    void* result = *(void**)((char*)obj + lbl_802329D0->_390);
    if (obj) {
        obj->vt = lbl_80214B30;
        obj->_38.~igRef<igObject>();
        obj->_18.~igRef<igObject>();
        obj->_14.~igRef<igObject>();
        obj->_10.~igRef<igObject>();
        if (obj) {
            obj->vt = __vt__13igNamedObject;
            obj->name.~igStringRef();
        }
        __dl__8igObjectFPv(obj);
    }
    return result;
}
