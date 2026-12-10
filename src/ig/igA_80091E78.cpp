// Engine unit .text 0x80091E78..0x80091F80: factory of a 0x18-byte object
// with two references, returning the default-value slot (1 function,
// equivalent in docs/EQUIVALENT.md).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern void* lbl_801FEB08[];
extern void* lbl_801FE974[];
extern void* lbl_80201700[];
}

// Layout of the 0x18-byte engine object: igObject followed by two owned
// references.
struct EngineObj18 {
    void** vtable;   // 0x00
    igU32 refCount;  // 0x04
    igU8 _08[0x04];
    igObject* ref0C; // 0x0C
    igObject* ref10; // 0x10
};

extern "C" igS32 fn_80091E78() {
    EngineObj18* obj = (EngineObj18*)igObject::operator new(0x18, 0);
    if (obj != 0) {
        ::new ((void*)obj) igObject;
        obj->vtable = lbl_801FEB08;
        obj->vtable = lbl_801FE974;
        obj->vtable = lbl_80201700;
        obj->ref0C = 0;
        obj->ref10 = 0;
    }
    igS32 value = *(igS32*)((char*)obj + lbl_802329D0->_390);
    if (obj != 0) {
        obj->vtable = lbl_80201700;
        if (obj->ref10 != 0)
            obj->ref10->release();
        if (obj->ref0C != 0)
            obj->ref0C->release();
        igObject::operator delete(obj);
    }
    return value;
}
