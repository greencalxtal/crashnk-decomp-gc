// Engine unit .text 0x8009F074..0x8009F0D8: indexed pair of float getters and
// a reset that fills two float pairs with a constant and clears the state
// bytes (2 functions). Reconstructed from the retail disassembly.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

extern "C" {
extern igF32 lbl_801E6F98;
}

extern "C" void fn_8009F074(void* self, igU32 index, igF32* a, igF32* b) {
    char* p = (char*)self + (index & 0xFFFF) * 4;
    *a = *(igF32*)(p + 0x10);
    *b = *(igF32*)(p + 0x18);
}

extern "C" void fn_8009F090(void* self) {
    igF32 value = lbl_801E6F98;
    for (igS32 i = 0; i < 2; i++) {
        *(igF32*)((char*)self + 0x10 + i * 4) = value;
        *(igF32*)((char*)self + 0x18 + i * 4) = value;
    }
    *(igU8*)((char*)self + 0x2C) = 0;
    *(igU8*)((char*)self + 0x2D) = 0;
    *(igU8*)((char*)self + 0x2E) = 0;
    *(igU8*)((char*)self + 0x2F) = 0;
    *(igU32*)((char*)self + 0x20) = 0;
    *(igU8*)((char*)self + 0x30) = 0;
}
