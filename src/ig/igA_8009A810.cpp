// Engine unit .text 0x8009A810..0x8009A868: asks virtual slot 0x338 of the
// argument for a value derived from the pointer at +0x10 of self and forwards
// it to slot 0x74 of self (1 function). Reconstructed from the retail
// disassembly. Flags: cflags_engine (GC/2.7).

#include "ig/ig_vtable.h"

typedef void* (*VFn1)(void*, void*);

extern "C" void fn_8009A810(void* self, void* object) {
    VFn1 slot = ((VFn1*)(*(void***)object))[0x338 / 4];
    void* value = slot(object, *(void**)((char*)self + 0x10));
    ((igObjectVt*)self)->v0x074(value);
}
