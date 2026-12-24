// REL unit .text 0x35188..0x35324 (cold): fn_1_35188, a bit-stream reader.
//
// Bit stream (reader layout): buffer +0x4, position in bits +0xC, limit in
// bits +0x10. A read that would pass the limit returns 0 and changes nothing.
// Otherwise up to 32 bits are copied LSB first from the stream into a 4-byte
// buffer, the position advances, and the bytes come back as a little-endian
// word. Retail copies through a stack word and byte-swaps it; here the bytes
// are assembled by shifts, so the result does not depend on host byte order.
//
// EQUIVALENT (docs/EQUIVALENT.md): same bits, same position update, same
// return value. The copy is done in the same byte-wide chunks as retail, and
// the requested count must be at most 32 (retail's buffer is 4 bytes).

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;

#define W(p, o) (*(u32*)((u8*)(p) + (o)))
#define P(p, o) (*(u8**)((u8*)(p) + (o)))

extern "C" u32 fn_1_35188(void* br, u32 nbits) {
    u8 buf[4] = {0, 0, 0, 0};
    u32 src = W(br, 0xC);
    u32 dst = 0;
    u32 rem = nbits;

    if (src + nbits > W(br, 0x10)) {
        return 0;
    }

    // Whole bytes first, when the source is byte aligned.
    if ((src & 7) == 0 && (nbits >> 3) != 0) {
        u32 n = nbits >> 3;
        u8* data = P(br, 0x4);
        u32 i;
        for (i = 0; i < n; i++) {
            buf[i] = data[(src >> 3) + i];
        }
        dst = n * 8;
        src += dst;
        rem = nbits & 7;
    }

    // Remaining bits, at most one byte-aligned chunk per pass.
    while (rem != 0) {
        u32 dOff = dst & 7;
        u32 sOff = src & 7;
        u32 k = 8 - dOff;
        u32 mask;
        u32 bits;
        if (rem < k) {
            k = rem;
        }
        if (8 - sOff < k) {
            k = 8 - sOff;
        }
        mask = (1u << k) - 1;
        if (k == 8) {
            buf[dst >> 3] = 0;
            bits = P(br, 0x4)[src >> 3];
        } else {
            buf[dst >> 3] = (u8)(buf[dst >> 3] & ~(mask << dOff));
            bits = (P(br, 0x4)[src >> 3] >> sOff) & mask;
        }
        buf[dst >> 3] = (u8)(buf[dst >> 3] | (bits << dOff));
        dst += k;
        src += k;
        rem -= k;
    }

    W(br, 0xC) += nbits;
    return (u32)buf[0] | ((u32)buf[1] << 8) | ((u32)buf[2] << 16) | ((u32)buf[3] << 24);
}
