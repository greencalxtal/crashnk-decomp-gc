// Engine unit .text 0x8009DA98..0x8009DB60: factory that allocates a 0xC-byte
// igObject, installs two vtable pointers, reads a context-dependent field,
// releases the reference at +8, deletes the wrapper and returns the field
// (1 function). Reconstructed from the retail disassembly.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern void* lbl_801FEB80;
extern void* lbl_80204AD0;
}

extern "C" void* fn_8009DA98() {
    igObject* object = (igObject*)igObject::operator new(0xC, (igMemoryPool*)0);
    if (object != 0) {
        ::new ((void*)object) igObject();
        *(void**)object = &lbl_801FEB80;
        *(void**)object = &lbl_80204AD0;
        *(void**)((char*)object + 8) = 0;
    }
    igS32 offset = *(igS32*)((char*)lbl_802329D0 + 0x390);
    void* result = *(void**)((char*)object + offset);
    if (object != 0) {
        *(void**)object = &lbl_80204AD0;
        igObject* inner = *(igObject**)((char*)object + 8);
        if (inner != 0)
            inner->release();
        igObject::operator delete(object);
    }
    return result;
}
