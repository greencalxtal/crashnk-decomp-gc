// Engine unit .text 0x8009FBB4..0x8009FC98: factory for the 12-byte object
// with the lbl_80205670 vtable; returns the context field at +0x390 and
// destroys the temporary (base vtable chain, refcounted member at +8)
// (1 function). Reconstructed from the retail disassembly.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern char lbl_802056EC[];
extern void __ct__8igObjectFv(void* self);
extern char lbl_80204B78[];
extern char lbl_80205670[];
}

struct SmallObject {
    void* vtable;
    igU32 refCount;
    igObject* member;
};

extern "C" void* fn_8009FBB4() {
    SmallObject* object = (SmallObject*)igObject::operator new(0xC, (igMemoryPool*)0);
    if (object != 0) {
        __ct__8igObjectFv(object);
        object->vtable = lbl_802056EC;
        object->vtable = lbl_80204B78;
        object->member = 0;
        object->vtable = lbl_80205670;
    }
    void* result = *(void**)((char*)object + lbl_802329D0->_390);
    if (object != 0) {
        object->vtable = lbl_80205670;
        object->vtable = lbl_80204B78;
        if (object->member != 0)
            object->member->release();
        igObject::operator delete(object);
    }
    return result;
}
