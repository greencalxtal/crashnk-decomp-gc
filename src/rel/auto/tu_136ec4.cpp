// REL unit .text 0x136EC4..0x136ED8: 1 << field, where the 5-bit field sits at
// bits 7..11 of the big-endian half at +0x18 (byte 0x18 low nibble, bit 7 of 0x19).
#include "rel/block_heap.h"

extern "C" {
u32 fn_1_136EC4(Heap* self) {
    u8* f = (u8*)self + 0x18;
    u32 idx = (f[1] >> 7) | ((f[0] & 0x0F) << 1);
    return 1u << idx;
}
}
