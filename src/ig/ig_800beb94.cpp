// Engine unit .text 0x800BEB94..0x800BEBBC. Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

// Swaps the two nibbles of each byte.
extern "C" void fn_800BEB94(void* self, igU8* p, igS32 n) {
    for (igS32 i = 0; i < n; i++, p++) {
        igU8 v = p[0];
        p[0] = (igU8)(((v & 0xF) << 4) | ((v >> 4) & 0xF));
    }
}
