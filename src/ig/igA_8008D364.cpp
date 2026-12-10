// Engine unit .text 0x8008D364..0x8008D43C: clears a container's count and
// builds a temporary engine object to read the default-value slot of the
// global context (2 functions).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. The object is laid out by hand so the vtable stores name
// the retail class tables. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" char lbl_801FEB08[];
extern "C" char lbl_80200810[];
extern "C" void __ct__8igObjectFv(void* self);

extern "C" void fn_8008D364(void* self) {
    void* list = *(void**)((char*)self + 0x0C);
    *(igU32*)((char*)list + 8) = 0;
}

struct Temp {
    void* vt;       // 0x00
    igU32 refCount; // 0x04
    igU8 _08[4];
    igRef<igObject> _0C;    // 0x0C
};

extern "C" void* fn_8008D374() {
    Temp* obj = (Temp*)igObject::operator new(0x10, (igMemoryPool*)0);
    if (obj) {
        __ct__8igObjectFv(obj);
        obj->vt = lbl_801FEB08;
        obj->vt = lbl_80200810;
        obj->_0C._p = 0;
    }
    void* result = *(void**)((char*)obj + lbl_802329D0->_390);
    if (obj) {
        obj->vt = lbl_80200810;
        obj->_0C.~igRef<igObject>();
        igObject::operator delete(obj);
    }
    return result;
}
