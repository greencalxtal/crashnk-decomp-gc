// REL unit .text 0x62AC0..0x637F0 (from tu_061b60).
//
// Vector decoders of the compressed-sample bit stream (same stream layout as
// fn_1_637F0): fn_1_62AC0 reads four n-bit fields mapped into [lo, hi] and
// stores them as (x, y, z) at +0/+4/+8 and the negated first field at +0xC,
// fn_1_63194 reads three (n-1)-bit magnitudes, each followed by a sign bit,
// scaled by `scale / (2^(n-1) - 1)`.
//
// Names are local placeholders: only offsets and constants are verified.

typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

struct BitStream {
    u32 _00;
    u8* data;   // 0x04
    u32 _08;
    u32 pos;    // 0x0C
    u32 limit;  // 0x10
};

// Retail inlines this (byte-wise copy into a 4-byte buffer, byte swap); all
// callers pass at most 32 bits, read here directly as little-endian bits.
static inline u32 readBits(BitStream* s, u32 nbits) {
    u32 raw = 0;
    if (s->pos + nbits <= s->limit) {
        for (u32 i = 0; i < nbits; i++) {
            u32 bit = s->pos + i;
            raw |= ((s->data[bit >> 3] >> (bit & 7)) & 1) << i;
        }
        s->pos += nbits;
    }
    return raw;
}

static inline bool readBit(BitStream* s) {
    u32 p = s->pos;
    if (p + 1 > s->limit) return false;
    s->pos = p + 1;
    return (s->data[p >> 3] >> (p & 7)) & 1;
}

extern "C" {

void fn_1_62AC0(BitStream* s, f32* out, u32 nbits, f32 lo, f32 hi) {
    f32 step = (hi - lo) / (f32)((1 << nbits) - 1);
    // separate products: retail does not fuse the multiply-adds
    f32 t = (f32)readBits(s, nbits) * step;
    out[3] = -(t + lo);
    t = (f32)readBits(s, nbits) * step;
    f32 x = t + lo;
    t = (f32)readBits(s, nbits) * step;
    f32 y = t + lo;
    out[0] = x;
    out[1] = y;
    t = (f32)readBits(s, nbits) * step;
    out[2] = t + lo;
}

static inline f32 readSigned(BitStream* s, u32 n, f32 step) {
    u32 mag = readBits(s, n);
    f32 sign = readBit(s) ? 1.0f : -1.0f;
    return (f32)mag * step * sign;
}

void fn_1_63194(BitStream* s, f32* out, int nbits, f32 scale) {
    u32 n = nbits - 1;
    f32 step = scale / (f32)((1 << n) - 1);
    out[0] = readSigned(s, n, step);
    out[1] = readSigned(s, n, step);
    out[2] = readSigned(s, n, step);
}

}
