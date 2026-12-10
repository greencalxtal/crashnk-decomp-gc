// Engine unit .text 0x80087BC4..0x80087CE8: builds a temporary engine object,
// reads the default-value slot of the global context from it and destroys it
// again, returning the slot (1 function).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. The object is laid out by hand (vtable, refcount, three
// igRef members) so the vtable stores name the retail class table
// lbl_801FEBF0 instead of a vtable generated for a local class. Flags:
// cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" char lbl_801FEBF0[];
extern "C" void __ct__8igObjectFv(void* self);

struct Temp {
    void* vt;               // 0x00
    igU32 refCount;         // 0x04
    igRef<igObject> _08;    // 0x08
    igRef<igObject> _0C;    // 0x0C
    igRef<igObject> _10;    // 0x10
};

extern "C" void* fn_80087BC4() {
    Temp* obj = (Temp*)igObject::operator new(0x14, (igMemoryPool*)0);
    if (obj) {
        __ct__8igObjectFv(obj);
        obj->vt = lbl_801FEBF0;
        obj->_08._p = 0;
        obj->_0C._p = 0;
        obj->_10._p = 0;
    }
    void* result = *(void**)((char*)obj + lbl_802329D0->_390);
    if (obj) {
        obj->vt = lbl_801FEBF0;
        obj->_10.~igRef<igObject>();
        obj->_0C.~igRef<igObject>();
        obj->_08.~igRef<igObject>();
        igObject::operator delete(obj);
    }
    return result;
}
