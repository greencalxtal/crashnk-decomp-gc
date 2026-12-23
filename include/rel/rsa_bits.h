// Shared helpers for the VV RSA and bit-stream units (REL 0x1776D0..0x1787BC).
// Bits are LSB-first inside each byte, as in retail. Words taken from byte
// buffers are big-endian (what lwz does on GC), so the port reads the same.

#ifndef REL_RSA_BITS_H
#define REL_RSA_BITS_H

typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;

// Reader: buf at +4, pos (bits) at +0xC, limit (bits) at +0x10.
struct BitReader {
    u32 w0;
    u8* buf;
    u32 w8;
    u32 pos;
    u32 limit;
};

// Writer: buf at +4, limit (bits) at +8, pos (bits) at +0x10.
struct BitWriter {
    u32 w0;
    u8* buf;
    u32 limit;
    u32 w0c;
    u32 pos;
};

// RSA box: owner +0, rng word +4, 16 output bytes +8, modulus n +0x18,
// exponent d +0x1C, aux +0x20.
struct RsaBox {
    void* owner;
    u32 len;
    u8 out[16];
    u32 n;
    u32 d;
    u32 x20;
};

typedef u32 (*RngFn)(void*, u32);

// Vtable slot +0x14 of the RNG object: returns a value in [0, max].
static inline u32 rng_next(void* rng, u32 max) {
    void** vt = *(void***)rng;
    return ((RngFn*)vt)[5](rng, max);
}

static inline u32 be32(const u8* p) {
    return ((u32)p[0] << 24) | ((u32)p[1] << 16) | ((u32)p[2] << 8) | (u32)p[3];
}

// Copies n bits from src (bit spos) to dst (bit dpos), other dst bits kept.
static inline void copy_bits(u8* dst, u32 dpos, const u8* src, u32 spos, u32 n) {
    for (u32 i = 0; i < n; i++) {
        u32 sp = spos + i;
        u32 dp = dpos + i;
        u8 bit = (src[sp >> 3] >> (sp & 7)) & 1;
        u8 m = (u8)(1u << (dp & 7));
        if (bit) {
            dst[dp >> 3] |= m;
        } else {
            dst[dp >> 3] &= (u8)~m;
        }
    }
}

// Reads n bits into dst from bit 0; skipped whole when it would pass the limit.
static inline void read_bits(BitReader* r, u8* dst, u32 n) {
    if (r->pos + n <= r->limit) {
        copy_bits(dst, 0, r->buf, r->pos, n);
        r->pos += n;
    }
}

// Writes n bits from src into the stream; skipped whole when it would pass the limit.
static inline void write_bits(BitWriter* w, const u8* src, u32 n) {
    if (w->pos + n <= w->limit) {
        copy_bits(w->buf, w->pos, src, 0, n);
        w->pos += n;
    }
}

#endif
