// Engine unit .text 0x800A0BF4..0x800A0C68: calls virtual slot 0x50 of every
// element of the array owned by the container at +8, passing self
// (1 function). Reconstructed from the retail disassembly.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_vtable.h"

extern "C" void fn_800A0BF4(void* self) {
    igS32 count = *(igS32*)((char*)*(void**)((char*)self + 8) + 8);
    for (igS32 i = 0; i < count; i++) {
        void* container = *(void**)((char*)self + 8);
        igObjectVt* element =
            *(igObjectVt**)((char*)(*(void**)((char*)container + 0x10)) + i * 4);
        element->v0x050(self);
    }
}
