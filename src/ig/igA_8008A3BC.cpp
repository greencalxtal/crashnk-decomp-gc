// Engine unit .text 0x8008A3BC..0x8008A43C: builds a temporary engine object,
// reads the default-value slot of the global context from it, deletes it and
// returns the slot (1 function).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. The object is laid out by hand so the vtable stores name
// the retail class tables. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" char lbl_801FEB08[];
extern "C" char lbl_801FE974[];
extern "C" char lbl_801FF7F0[];
extern "C" void __ct__8igObjectFv(void* self);

struct Temp {
    void* vt;       // 0x00
    igU32 refCount; // 0x04
    igU8 _08[0x40 - 0x08];
};

extern "C" void* fn_8008A3BC() {
    Temp* obj = (Temp*)igObject::operator new(0x40, (igMemoryPool*)0);
    if (obj) {
        __ct__8igObjectFv(obj);
        obj->vt = lbl_801FEB08;
        obj->vt = lbl_801FE974;
        obj->vt = lbl_801FF7F0;
    }
    void* result = *(void**)((char*)obj + lbl_802329D0->_390);
    igObject::operator delete(obj);
    return result;
}
