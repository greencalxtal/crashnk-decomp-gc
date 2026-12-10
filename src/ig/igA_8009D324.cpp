// Engine unit .text 0x8009D324..0x8009D340: stores four words at +0xC..+0x18
// and two floats at +0x20/+0x24 (1 function). Reconstructed from the retail
// disassembly. Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

extern "C" void fn_8009D324(void* self, igS32 a, igS32 b, igS32 c, igS32 d,
                            igF32 e, igF32 f) {
    *(igS32*)((char*)self + 0x0C) = a;
    *(igS32*)((char*)self + 0x10) = b;
    *(igS32*)((char*)self + 0x14) = c;
    *(igS32*)((char*)self + 0x18) = d;
    *(igF32*)((char*)self + 0x20) = e;
    *(igF32*)((char*)self + 0x24) = f;
}
