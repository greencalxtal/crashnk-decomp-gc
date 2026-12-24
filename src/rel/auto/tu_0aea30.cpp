// main_rel unit .text 0xAEA30-0xAECE4
// fn_1_AEA30: appends the low byte of each of two source words (+8, +0xC) to a
// BitStream, LSB first, each only if 8 more bits fit before the stream size.
#include "global.h"
#include "rel/bitstream.h"

struct ByteSource {
    u8 pad0[8];
    u32 w1;
    u32 w2;
};

// shortcut: bit-by-bit write, same bytes as the retail byte-merge path.
static void WriteByte(BitStream* d, u32 value) {
    unsigned long p = d->writePos;
    unsigned long i;

    if (p + 8 > d->size) {
        return;
    }
    for (i = 0; i < 8; i++) {
        unsigned long bit = p + i;
        u8 mask = (u8)(1 << (bit & 7));
        if ((value >> i) & 1) {
            d->data[bit >> 3] |= mask;
        } else {
            d->data[bit >> 3] &= (u8)~mask;
        }
    }
    d->writePos = p + 8;
}

extern "C" void fn_1_AEA30(ByteSource* src, BitStream* dst) {
    WriteByte(dst, src->w1);
    WriteByte(dst, src->w2);
}
