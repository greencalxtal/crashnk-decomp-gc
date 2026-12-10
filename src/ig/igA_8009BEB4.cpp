// Engine unit .text 0x8009BEB4..0x8009BEE8: forwards to virtual slot 0x50 of
// the second argument with argument 13 (the first argument is unused)
// (1 function). Reconstructed from the retail disassembly.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_vtable.h"

extern "C" void fn_8009BEB4(void* self, igObjectVt* object) {
    (void)self;
    object->v0x050((void*)13);
}
