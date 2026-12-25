// REL unit .text 0xE260C..0xE27D0 (weapons: 5-bit stream read and dispatch).
//
// fn_1_E260C reads 5 bits from the stream at arg1 (buffer at arg1+4, read
// position at arg1+0xC, limit at arg1+0x10) into a byte-swapped word, then
// reads one more bit: fn_1_A1BD8(*lbl_1_bss_237EC, value) when it is set,
// fn_1_A1D34(*lbl_1_bss_237EC, value) otherwise.
//
// The bit copy is written as the same byte-chunk loop retail uses (n =
// min(remaining, 8 - dst bit, 8 - src bit), clear n destination bits, extract n
// source bits, or them in).
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0e260c.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed long s32;

extern "C" {
void fn_1_A1BD8(void* p, u32 value);
void fn_1_A1D34(void* p, u32 value);
extern void* lbl_1_bss_237EC;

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

void fn_1_E260C(void* self, void* stream) {
    u32 value = read_bits(stream, 5);
    if (read_bit(stream)) {
        fn_1_A1BD8(lbl_1_bss_237EC, value);
    } else {
        fn_1_A1D34(lbl_1_bss_237EC, value);
    }
}
}
