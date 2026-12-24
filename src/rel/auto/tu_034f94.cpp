// REL unit .text 0x34F94..0x35188 (fn_1_34F94: signed bit-field reader).
// Reads nbits LSB-first from the bit stream, then one sign bit that negates
// the value. Past the stream end (bit+nbits > cap) the value is 0 and the
// position is not advanced; the sign bit is read only if it fits.
// shortcut: the retail byte-wise copy is replaced by a bit loop (same result).

typedef unsigned char u8;
typedef signed long s32;
typedef unsigned long u32;

struct BitStream {
    u8 pad0[4];
    u8* data;  // 0x04
    u8 pad8[4];
    u32 bit;   // 0x0C
    u32 cap;   // 0x10
};

extern "C" s32 fn_1_34F94(BitStream* s, u32 nbits) {
    u32 v = 0;
    if (s->bit + nbits <= s->cap) {
        for (u32 i = 0; i < nbits; i++) {
            u32 p = s->bit + i;
            v |= (u32)((s->data[p >> 3] >> (p & 7)) & 1) << i;
        }
        s->bit += nbits;
    }
    u32 neg = 0;
    if (s->bit + 1 <= s->cap) {
        u32 p = s->bit;
        neg = (s->data[p >> 3] >> (p & 7)) & 1;
        s->bit = p + 1;
    }
    return neg ? -(s32)v : (s32)v;
}
