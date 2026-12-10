// Engine unit .text 0x80089184..0x80089258: builds a temporary engine object,
// reads the default-value slot of the global context from it and destroys it
// again, returning the slot (1 function).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. The object is laid out by hand so the three vtable
// stores name the retail class tables instead of a vtable generated for a
// local class. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" char lbl_801FEB08[];
extern "C" char lbl_801FE974[];
extern "C" char lbl_801FF11C[];
extern "C" void __ct__8igObjectFv(void* self);

struct Temp {
    void* vt;               // 0x00
    igU32 refCount;         // 0x04
    igU8 _08[0x10];
    igRef<igObject> _18;    // 0x18
    igU8 _1C[0x24 - 0x1C];
};

extern "C" void* fn_80089184() {
    Temp* obj = (Temp*)igObject::operator new(0x24, (igMemoryPool*)0);
    if (obj) {
        __ct__8igObjectFv(obj);
        obj->vt = lbl_801FEB08;
        obj->vt = lbl_801FE974;
        obj->vt = lbl_801FF11C;
        obj->_18._p = 0;
    }
    void* result = *(void**)((char*)obj + lbl_802329D0->_390);
    if (obj) {
        obj->vt = lbl_801FF11C;
        obj->_18.~igRef<igObject>();
        igObject::operator delete(obj);
    }
    return result;
}
