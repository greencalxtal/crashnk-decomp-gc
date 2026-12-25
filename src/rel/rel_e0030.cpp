// REL unit .text 0xE0030..0xE01C8 (weapons: bit-stream read helper).
//
// fn_1_E0030 runs the base fn_1_D1530(self), then reads 2 bits from the stream
// (buffer at stream+4, read position at stream+0xC, limit at stream+0x10) and
// stores the byte-swapped result at self+0x90 (0 when the bits do not fit).
// fn_1_E0188 runs fn_1_D1C78(self, arg1) and copies arg1->0xD0 to self+0x90.
//
// The bit copy is written as the same byte-chunk loop retail uses (n =
// min(remaining, 8 - dst bit, 8 - src bit), clear n destination bits, extract n
// source bits, or them in); the source is read big-endian and the assembled
// word is byte-swapped.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0e0030.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed long s32;

extern "C" {
void fn_1_D1530(void* self, void*);
void fn_1_D1C78(void* self, void* src);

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

void fn_1_E0030(void* self, void* stream) {
    fn_1_D1530(self, stream);
    *(u32*)((char*)self + 0x90) = read_bits(stream, 2);
}

void fn_1_E0188(void* self, void* src) {
    fn_1_D1C78(self, src);
    *(u32*)((char*)self + 0x90) = *(u32*)((char*)src + 0xD0);
}
}
