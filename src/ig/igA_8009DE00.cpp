// Engine unit .text 0x8009DE00..0x8009DEAC: releases every element of the
// container at +8, zeroes the array and resets the count (1 function).
// Reconstructed from the retail disassembly. Flags: cflags_engine (GC/2.7).

#include "ig/ig_object.h"

extern "C" void fn_8009DE00(void* self) {
    void* container = *(void**)((char*)self + 8);
    igS32 count = *(igS32*)((char*)container + 8);
    for (igS32 i = 0; i < count; i++) {
        igObject* element =
            *(igObject**)((char*)(*(void**)((char*)container + 0x10)) + i * 4);
        if (element != 0)
            element->release();
    }
    igS32 remaining = *(igS32*)((char*)container + 8);
    if (remaining > 0) {
        void* array = *(void**)((char*)container + 0x10);
        igS32 offset = 0;
        do {
            *(void**)((char*)array + offset) = 0;
            offset += 4;
        } while (--remaining);
    }
    *(igS32*)((char*)container + 8) = 0;
}
