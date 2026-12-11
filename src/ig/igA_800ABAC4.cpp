// Engine unit .text 0x800ABAC4..0x800ABB2C: creates the 0x24-byte object with
// the lbl_802079F8 vtable, returns the context field at +0x390 and deletes the
// temporary (1 function). Reconstructed from the retail disassembly.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern char lbl_802079F8[];
extern void __ct__8igObjectFv(void* self);
}

struct SmallObject {
    void* vtable;
    igU32 refCount;
};

extern "C" void* fn_800ABAC4() {
    SmallObject* object = (SmallObject*)igObject::operator new(0x24, (igMemoryPool*)0);
    if (object != 0) {
        __ct__8igObjectFv(object);
        object->vtable = lbl_802079F8;
    }
    void* result = *(void**)((char*)object + lbl_802329D0->_390);
    igObject::operator delete(object);
    return result;
}
