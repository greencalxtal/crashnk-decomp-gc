// Engine unit .text 0x8009FE34..0x8009FF08: factory for the 0x34-byte object
// with the lbl_802055D8 vtable; returns the context field at +0x390 and
// destroys the temporary (base vtable chain, refcounted member at +0x28)
// (1 function). Reconstructed from the retail disassembly.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern char lbl_802056EC[];
extern void __ct__8igObjectFv(void* self);
extern char lbl_80205898[];
extern char lbl_802055D8[];
}

struct MidObject {
    void* vtable;
    igU32 refCount;
    igU8 _08[0x20];
    igObject* member;
};

extern "C" void* fn_8009FE34() {
    MidObject* object = (MidObject*)igObject::operator new(0x34, (igMemoryPool*)0);
    if (object != 0) {
        __ct__8igObjectFv(object);
        object->vtable = lbl_802056EC;
        object->vtable = lbl_80205898;
        object->vtable = lbl_802055D8;
        object->member = 0;
    }
    void* result = *(void**)((char*)object + lbl_802329D0->_390);
    if (object != 0) {
        object->vtable = lbl_802055D8;
        if (object->member != 0)
            object->member->release();
        igObject::operator delete(object);
    }
    return result;
}
