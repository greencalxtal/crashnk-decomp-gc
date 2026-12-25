// Engine unit .text 0x8009D380..0x8009D454: factory that allocates a 0x28-byte
// igObject, installs three vtable pointers, reads a context-dependent field,
// releases the reference at +0x1C, deletes the wrapper and returns the field
// (1 function). Reconstructed from the retail disassembly.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern void* lbl_801FEB08;
extern void* lbl_801FE974;
extern void* lbl_80204918;
}

extern "C" void* fn_8009D380() {
    igObject* object = (igObject*)igObject::operator new(0x28, (igMemoryPool*)0);
    if (object != 0) {
        ::new ((void*)object) igObject();
        *(void**)object = &lbl_801FEB08;
        *(void**)object = &lbl_801FE974;
        *(void**)object = &lbl_80204918;
        *(void**)((char*)object + 0x1C) = 0;
    }
    igS32 offset = *(igS32*)((char*)lbl_802329D0 + 0x390);
    void* result = *(void**)((char*)object + offset);
    if (object != 0) {
        *(void**)object = &lbl_80204918;
        igObject* inner = *(igObject**)((char*)object + 0x1C);
        if (inner != 0)
            inner->release();
        igObject::operator delete(object);
    }
    return result;
}
