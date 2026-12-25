// REL unit .text 0xE1C14..0xE1DC0 (weapons: 32-bit stream read and submit).
//
// fn_1_E1C14 reads 0x20 bits from the stream at arg1 (buffer at arg1+4, read
// position at arg1+0xC, limit at arg1+0x10) into a byte-swapped word and
// submits it: fn_1_25B08(fn_1_258D0(*lbl_1_bss_84C0), value).
//
// The bit copy is written as the same byte-chunk loop retail uses (n =
// min(remaining, 8 - dst bit, 8 - src bit), clear n destination bits, extract n
// source bits, or them in).
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0e1c14.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed long s32;

extern "C" {
void* fn_1_258D0(void* p);
void fn_1_25B08(void* h, u32 value);
extern void* lbl_1_bss_84C0;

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

void fn_1_E1C14(void* self, void* stream) {
    u32 value = read_bits(stream, 0x20);
    fn_1_25B08(fn_1_258D0(lbl_1_bss_84C0), value);
}
}
