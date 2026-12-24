// REL unit .text 0x553C4..0x55648 (hot census functions, front end): the
// bit-stream writer helper fn_1_553C4. It writes (n-1) bits of a scaled
// float value into the bit buffer at +4 (capacity +8, position +0x10), then
// the sign of the original value (1 = positive). Bits fill each byte from the
// least significant one.
//
// EQUIVALENT, not matching (see the ledger): same bit layout, field offsets
// and conversions as retail; mwcc expands the bit copy differently.
//
// Every call argument count and every field offset below was read from the
// retail disassembly (build/GCNE7D/main_rel/asm/rel/equiv_553c4.s).

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

struct BitStream {
    /* 0x00 */ u32 unk0;
    /* 0x04 */ u8* data;
    /* 0x08 */ u32 capacity;
    /* 0x0C */ u32 unkC;
    /* 0x10 */ u32 pos;
};

extern "C" u32 __cvt_fp2unsigned(f32 f);

// Copy `count` bits from the start of src to bit `d` of the stream.
static inline void copyBits(BitStream* bs, u32 d, const u8* src, u32 count) {
    u32 s = 0;

    if ((d & 7) == 0 && (count >> 3) != 0) {
        u32 db = d >> 3;
        u32 sb = 0;
        u32 bytes;
        for (bytes = count >> 3; bytes != 0; bytes--)
            bs->data[db++] = src[sb++];
        d = db << 3;
        s = sb << 3;
        count &= 7;
    }
    while (count != 0) {
        u32 sbit = s & 7;
        u32 dbit = d & 7;
        u32 chunk = 8 - dbit;
        u32 left = 8 - sbit;
        if (count < left)
            left = count;
        if (left < chunk)
            chunk = left;
        bs->data[d >> 3] =
            chunk == 8 ? 0 : bs->data[d >> 3] & ~(((1 << chunk) - 1) << dbit);
        bs->data[d >> 3] |=
            (chunk == 8 ? src[s >> 3] : (src[s >> 3] >> sbit) & ((1 << chunk) - 1))
            << dbit;
        s += chunk;
        d += chunk;
        count -= chunk;
    }
}

// 0x553C4: write n-1 bits of |f1| (clamped to f2) and the sign bit.
extern "C" void fn_1_553C4(BitStream* bs, s32 n, f32 f1, f32 f2) {
    u8 src[4];
    s32 sign = (f1 > 0.0f);
    u32 value;

    f1 = f1 * (sign ? 1.0f : -1.0f);
    f1 = f1 < f2 ? f1 : f2;
    value = __cvt_fp2unsigned(f1 * ((f32)((1 << (n - 1)) - 1) / f2));
    if (bs->pos + n - 1 <= bs->capacity) {
        src[0] = (u8)value;
        src[1] = (u8)(value >> 8);
        src[2] = (u8)(value >> 16);
        src[3] = (u8)(value >> 24);
        copyBits(bs, bs->pos, src, n - 1);
        bs->pos = bs->pos + n - 1;
    }
    if (bs->pos + 1 <= bs->capacity) {
        u32 pos = bs->pos;
        bs->pos = pos + 1;
        if (sign)
            bs->data[pos >> 3] |= 1 << (pos & 7);
        else
            bs->data[pos >> 3] &= ~(1 << (pos & 7));
    }
}
