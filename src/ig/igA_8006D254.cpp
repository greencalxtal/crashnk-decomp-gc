// Engine unit .text 0x8006D254..0x8006D344: factory of a 0x18-byte object
// with two references, returning the default-value slot (1 function,
// equivalent in docs/EQUIVALENT.md).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern void* lbl_801FC994[];
}

// Layout of the 0x18-byte engine object: igObject followed by two owned
// references.
struct EngineObj18 {
    void** vtable;   // 0x00
    igU32 refCount;  // 0x04
    igU8 _08[0x08];
    igObject* ref10; // 0x10
    igObject* ref14; // 0x14
};

extern "C" igS32 fn_8006D254() {
    EngineObj18* obj = (EngineObj18*)igObject::operator new(0x18, 0);
    if (obj != 0) {
        ::new ((void*)obj) igObject;
        obj->vtable = lbl_801FC994;
        obj->ref10 = 0;
        obj->ref14 = 0;
    }
    igS32 value = *(igS32*)((char*)obj + lbl_802329D0->_390);
    if (obj != 0) {
        obj->vtable = lbl_801FC994;
        if (obj->ref14 != 0)
            obj->ref14->release();
        if (obj->ref10 != 0)
            obj->ref10->release();
        igObject::operator delete(obj);
    }
    return value;
}
