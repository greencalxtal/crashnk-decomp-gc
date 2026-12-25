// REL unit .text 0xC5988..0xC5B78 (weapons: bit-stream read helpers).
//
// fn_1_C5988 runs the base fn_1_C2F58(self, stream), reads 3 bits from the
// stream (buffer at stream+4, read position at stream+0xC, limit at stream+0x10)
// storing the byte-swapped result at self+0x40 (0 when they do not fit), then
// reads one more bit into self+0x44.
// fn_1_C5B28 runs fn_1_C30B8(self, arg1), copies arg1->0x70 to self+0x40 and
// stores (arg1->0x74 != 0) at self+0x44.
//
// The bit copy is written as the same byte-chunk loop retail uses (n =
// min(remaining, 8 - dst bit, 8 - src bit), clear n destination bits, extract n
// source bits, or them in); the source is read big-endian and the assembled
// word is byte-swapped.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0c5988.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed long s32;

extern "C" {
void fn_1_C2F58(void* self, void* stream);
void fn_1_C30B8(void* self, void* src);

static inline u32 bswap32(u32 v) {
#ifdef PORT
    return v;  // little-endian host: the value is already in stream order
#else
    return (v >> 24) | ((v >> 8) & 0xFF00) | ((v << 8) & 0xFF0000) | (v << 24);
#endif
}

// Reads `count` bits from the stream into a 32-bit word, byte-swapped.
static u32 read_bits(void* stream, u32 count) {
    u8* buf = *(u8**)((char*)stream + 4);
    u32 pos = *(u32*)((char*)stream + 0xC);
    u32 limit = *(u32*)((char*)stream + 0x10);
    u32 value = 0;
    u32 dstBit = 0;
    u32 remain = count;
    u8* dst = (u8*)&value;

    if (pos + count > limit) {
        return 0;
    }
    while (remain != 0) {
        u32 n = 8 - (dstBit & 7);
        u32 m, dstByte, srcByte, bits;
        if (remain < n) {
            n = remain;
        }
        m = 8 - (pos & 7);
        if (n < m) {
            m = n;
        }
        n = m;
        dstByte = dstBit >> 3;
        srcByte = pos >> 3;
        if (n == 8) {
            dst[dstByte] = 0;
        } else {
            dst[dstByte] &= ~(((1u << n) - 1) << (dstBit & 7));
        }
        if (n == 8) {
            bits = buf[srcByte];
        } else {
            bits = ((1u << n) - 1) & ((s32)buf[srcByte] >> (pos & 7));
        }
        dst[dstByte] |= bits << (dstBit & 7);
        dstBit += n;
        pos += n;
        remain -= n;
    }
    *(u32*)((char*)stream + 0xC) = pos;
    return bswap32(value);
}

// Reads one bit from the stream, or 0 when it does not fit.
static u8 read_bit(void* stream) {
    u8* buf = *(u8**)((char*)stream + 4);
    u32 pos = *(u32*)((char*)stream + 0xC);
    u8 value = 0;

    if (pos + 1 <= *(u32*)((char*)stream + 0x10)) {
        value = (buf[pos >> 3] >> (pos & 7)) & 1;
        *(u32*)((char*)stream + 0xC) = pos + 1;
    }
    return value;
}

void fn_1_C5988(void* self, void* stream) {
    fn_1_C2F58(self, stream);
    *(u32*)((char*)self + 0x40) = read_bits(stream, 3);
    *(u8*)((char*)self + 0x44) = read_bit(stream);
}

void fn_1_C5B28(void* self, void* src) {
    fn_1_C30B8(self, src);
    *(u32*)((char*)self + 0x40) = *(u32*)((char*)src + 0x70);
    *(u8*)((char*)self + 0x44) = *(u32*)((char*)src + 0x74) != 0;
}
}
