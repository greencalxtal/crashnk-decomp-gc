// Engine unit .text 0x8006E46C..0x8006E5C4: factory of a 0x2C-byte object
// with four references, returning the default-value slot (1 function,
// equivalent in docs/EQUIVALENT.md).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern void* lbl_801FCBAC[];
}

// Layout of the 0x2C-byte engine object: igObject followed by four owned
// references.
struct EngineObj2C {
    void** vtable;   // 0x00
    igU32 refCount;  // 0x04
    igU8 _08[0x14];
    igObject* ref1C; // 0x1C
    igObject* ref20; // 0x20
    igObject* ref24; // 0x24
    igObject* ref28; // 0x28
};

extern "C" igS32 fn_8006E46C() {
    EngineObj2C* obj = (EngineObj2C*)igObject::operator new(0x2C, 0);
    if (obj != 0) {
        ::new ((void*)obj) igObject;
        obj->vtable = lbl_801FCBAC;
        obj->ref1C = 0;
        obj->ref20 = 0;
        obj->ref24 = 0;
        obj->ref28 = 0;
    }
    igS32 value = *(igS32*)((char*)obj + lbl_802329D0->_390);
    if (obj != 0) {
        obj->vtable = lbl_801FCBAC;
        if (obj->ref28 != 0)
            obj->ref28->release();
        if (obj->ref24 != 0)
            obj->ref24->release();
        if (obj->ref20 != 0)
            obj->ref20->release();
        if (obj->ref1C != 0)
            obj->ref1C->release();
        igObject::operator delete(obj);
    }
    return value;
}
