// REL unit .text 0x2FF58..0x30084: writes the low 3 bits of a value into a bit
// stream, LSB first (bit k of the value goes to stream bit pos+k). Nothing is
// written when pos + 3 exceeds the stream limit (in bits), otherwise pos += 3.
//
// Names are local placeholders: only offsets come from retail.
// Equivalent: retail byte-swaps the value and copies it bytewise, which yields
// the same bit order; written as bit operations so it does not depend on byte order.

typedef unsigned int u32;
typedef unsigned char u8;

struct BitSrc {
    char pad0[0xC];
    u32 value;              // 0x0C
};

struct BitSink {
    char pad0[4];
    u8* buf;                // 0x04
    u32 limit;              // 0x08: capacity in bits
    char pad0C[4];
    u32 pos;                // 0x10: next bit to write
};

extern "C" void fn_1_2FF58(BitSrc* src, BitSink* sink) {
    u32 pos = sink->pos;
    if (pos + 3 > sink->limit) {
        return;
    }
    u32 value = src->value;
    for (u32 k = 0; k < 3; k++) {
        u32 p = pos + k;
        u8 mask = (u8)(1 << (p & 7));
        if ((value >> k) & 1) {
            sink->buf[p >> 3] |= mask;
        } else {
            sink->buf[p >> 3] &= (u8)~mask;
        }
    }
    sink->pos = pos + 3;
}
