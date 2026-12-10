// Engine unit .text 0x8009CC28..0x8009CC7C: asks virtual slot 0x340 of the
// argument for a value, then forwards it to slot 0x74 of self (1 function).
// Reconstructed from the retail disassembly. Flags: cflags_engine (GC/2.7).

#include "ig/ig_vtable.h"

typedef void* (*VFn1)(void*);

extern "C" void fn_8009CC28(void* self, void* object) {
    VFn1* vtable = *(VFn1**)object;
    void* value = vtable[0x340 / 4](object);
    ((igObjectVt*)self)->v0x074(value);
}
