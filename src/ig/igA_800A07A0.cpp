// Engine unit .text 0x800A07A0..0x800A08B0: flag getter at +0x2C and factory
// for the 0x30-byte object with the lbl_802059A0 vtable; returns the context
// field at +0x390 and destroys the temporary (string at +0x24, refcounted
// member at +0x18) (2 functions). Reconstructed from the retail disassembly.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern char lbl_802056EC[];
extern void __ct__8igObjectFv(void* self);
extern char lbl_80205B80[];
extern char lbl_802059A0[];
}

struct WideObject {
    void* vtable;
    igU32 refCount;
    igU8 _08[0x10];
    igObject* member;
    igU8 _1C[8];
    igStringRef string;
};

struct FlagObject {
    igU8 _00[0x2C];
    igU8 flag;
};

extern "C" igU8 fn_800A07A0(FlagObject* object) {
    return object->flag;
}

extern "C" void* fn_800A07A8() {
    WideObject* object = (WideObject*)igObject::operator new(0x30, (igMemoryPool*)0);
    if (object != 0) {
        __ct__8igObjectFv(object);
        object->vtable = lbl_802056EC;
        object->vtable = lbl_80205B80;
        object->vtable = lbl_802059A0;
        object->member = 0;
        object->string._p = 0;
    }
    void* result = *(void**)((char*)object + lbl_802329D0->_390);
    if (object != 0) {
        object->vtable = lbl_802059A0;
        object->string.~igStringRef();
        if (object->member != 0)
            object->member->release();
        igObject::operator delete(object);
    }
    return result;
}
