// Engine unit .text 0x8009AC34..0x8009AC8C: asks virtual slot 0x1C8 of the
// argument for a value derived from the pointer at +0x10 of self and forwards
// it to slot 0x74 of self (1 function), the same shape as the fn_8009A810
// unit with another slot. Reconstructed from the retail disassembly.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_vtable.h"

typedef void* (*VFn1)(void*, void*);

extern "C" void fn_8009AC34(void* self, void* object) {
    VFn1 slot = ((VFn1*)(*(void***)object))[0x1C8 / 4];
    void* value = slot(object, *(void**)((char*)self + 0x10));
    ((igObjectVt*)self)->v0x074(value);
}
