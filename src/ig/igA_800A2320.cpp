// Engine unit .text 0x800A2320..0x800A2394: factory that allocates a 0x20-byte
// igObject, installs two vtable pointers, reads a context-dependent field,
// deletes the wrapper and returns the field (1 function). Reconstructed from
// the retail disassembly. Flags: cflags_engine (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern void* lbl_802065D8;
extern void* lbl_80206588;
}

extern "C" void* fn_800A2320() {
    igObject* object = (igObject*)igObject::operator new(0x20, (igMemoryPool*)0);
    if (object == 0)
        return 0;
#ifdef PORT
    ::new (object) igObject();
#else
    object->igObject::igObject();
#endif
    *(void**)object = &lbl_802065D8;
    *(void**)object = &lbl_80206588;
    igS32 offset = *(igS32*)((char*)lbl_802329D0 + 0x390);
    void* result = *(void**)((char*)object + offset);
    igObject::operator delete(object);
    return result;
}
