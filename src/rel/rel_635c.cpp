// REL unit .text 0x635C..0x67EC (carved out of auto/tu_0050d8): bit-stream
// string reader, called from fn_1_5BB8 with a 16-byte name buffer at self+0x40.
//
// fn_1_635C(reader, dst, maxLen): reads a 16-bit length n (LSB-first bits,
// little-endian value); copies min(n, maxLen - 1) bytes of 8 bits each into
// dst, skips the other n - copied bytes, and NUL-terminates dst. A read past
// the reader's bit length yields a zero byte and does not advance the cursor.
// The retail function returns nothing useful (r3 is zero at the exit).

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;

struct BitReader {
    u8 pad0[4];
    const u8* data;  // 0x04
    u32 pad8;        // 0x08 (unused here)
    u32 bit;         // 0x0C cursor, in bits
    u32 len;         // 0x10 total bits
};

static u32 readBitsLsb(BitReader* r, u32 n) {
    u32 v = 0;
    for (u32 i = 0; i < n; i++) {
        u32 p = r->bit + i;
        v |= (u32)((r->data[p >> 3] >> (p & 7)) & 1) << i;
    }
    r->bit += n;
    return v;
}

extern "C" {

void fn_1_635C(BitReader* r, char* dst, u32 maxLen) {
    u32 n = 0;
    if (r->bit + 16 <= r->len)
        n = readBitsLsb(r, 16);
    u32 cnt = (n < (u16)maxLen) ? n : (u32)(u16)((u16)maxLen - 1);
    for (u32 i = 0; i < cnt; i++) {
        if (r->bit + 8 <= r->len)
            dst[i] = (char)readBitsLsb(r, 8);
        else
            dst[i] = 0;
    }
    for (u32 i = cnt; i < n; i++) {
        if (r->bit + 8 <= r->len)
            r->bit += 8;
    }
    dst[cnt] = 0;
}
}
