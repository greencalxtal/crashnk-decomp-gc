// Engine unit .text 0x800A0720..0x800A0730: stores zero through two out
// pointers (the first argument is unused). Reconstructed from the retail
// disassembly. Flags: cflags_engine.

#include "ig/ig_types.h"

extern "C" void fn_800A0720(void* self, igS32* a, igS32* b) {
    (void)self;
    *a = 0;
    *b = 0;
}
