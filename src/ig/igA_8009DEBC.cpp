// Engine unit .text 0x8009DEBC..0x8009DF70: linear search of a 32-entry word
// array and a loop that calls virtual slot 0x50 of every element of a
// container (2 functions). Reconstructed from the retail disassembly.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_vtable.h"

extern "C" igS32 fn_8009DEBC(void* self, igS32 value) {
    void* array = *(void**)((char*)self + 8);
    for (igS32 i = 0; i < 32; i++) {
        if (value == *(igS32*)((char*)array + i * 4))
            return i;
    }
    return -1;
}

extern "C" void fn_8009DEF8(void* self, void* arg) {
    void* container = *(void**)((char*)self + 8);
    igS32 count = *(igS32*)((char*)container + 8);
    for (igS32 i = 0; i < count; i++) {
        igObjectVt* element =
            *(igObjectVt**)((char*)(*(void**)((char*)container + 0x10)) + i * 4);
        element->v0x050(arg);
    }
}
