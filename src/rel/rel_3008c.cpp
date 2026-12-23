// REL unit .text 0x3008C..0x30228: writes the low 5 bits of a value into a bit
// stream (LSB first), then one flag bit (set when the flag byte is non-zero,
// cleared otherwise). Each write is skipped when it would pass the stream limit
// (in bits); the flag is still tried after a skipped value write.
//
// Names are local placeholders: only offsets come from retail.
// Equivalent: retail byte-swaps the value and copies it bytewise, which yields
// the same bit order; written as bit operations so it does not depend on byte order.

typedef unsigned int u32;
typedef unsigned char u8;

struct BitSrc {
    char pad0[0xC];
    u32 value;              // 0x0C
    u8 flag;                // 0x10
};

struct BitSink {
    char pad0[4];
    u8* buf;                // 0x04
    u32 limit;              // 0x08: capacity in bits
    char pad0C[4];
    u32 pos;                // 0x10: next bit to write
};

extern "C" void fn_1_3008C(BitSrc* src, BitSink* sink) {
    u32 pos = sink->pos;
    if (pos + 5 <= sink->limit) {
        u32 value = src->value;
        for (u32 k = 0; k < 5; k++) {
            u32 p = pos + k;
            u8 mask = (u8)(1 << (p & 7));
            if ((value >> k) & 1) {
                sink->buf[p >> 3] |= mask;
            } else {
                sink->buf[p >> 3] &= (u8)~mask;
            }
        }
        sink->pos = pos + 5;
    }

    pos = sink->pos;
    if (pos + 1 <= sink->limit) {
        u8 mask = (u8)(1 << (pos & 7));
        sink->pos = pos + 1;
        if (src->flag != 0) {
            sink->buf[pos >> 3] |= mask;
        } else {
            sink->buf[pos >> 3] &= (u8)~mask;
        }
    }
}
