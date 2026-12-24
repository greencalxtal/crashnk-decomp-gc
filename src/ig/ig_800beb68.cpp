// Engine unit .text 0x800BEB68..0x800BEB90. Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

// Swaps the two bytes of each 16-bit pixel.
extern "C" void fn_800BEB68(void* self, igU8* p, igS32 n) {
    for (igS32 i = 0; i < n; i++, p += 2) {
        igU8 a = p[0];
        igU8 b = p[1];
        p[0] = b;
        p[1] = a;
    }
}
