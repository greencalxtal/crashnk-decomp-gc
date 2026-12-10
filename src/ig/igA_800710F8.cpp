// Engine unit .text 0x800710F8..0x8007112C: forward a byte to virtual slot
// 0x80 of the object (1 function).
// Reconstructed from the retail disassembly. Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

extern "C" void fn_800710F8(void** self, igS8 value) {
    igS8 tmp = value;
    ((void (*)(void*, igS8*))(*(void***)self)[0x80 / 4])(self, &tmp);
}
