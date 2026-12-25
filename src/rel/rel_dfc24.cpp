// REL unit .text 0xDFC24..0xDFDD4 (weapons: stream update + 2-bit write).
//
// fn_1_DFC24 calls the virtual +0x30; when it returns 0 (low byte) it calls the
// virtual +0x34 with 0, then runs the base update fn_1_CFF2C(self).
// fn_1_DFC84 runs the base fn_1_D0128(self, stream) and writes the two low bits
// of self+0xD0 into the stream at stream+4: bit position stream+0x10, capacity
// stream+8. The value is byte-swapped first and inserted big-endian, with the
// same byte-chunk loop retail uses (n = min(remaining, 8 - dst bit, 8 - src
// bit), clear n destination bits, extract n source bits, or them in).
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0dfc24.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed long s32;

extern "C" {
void fn_1_CFF2C(void* self);
void fn_1_D0128(void* self, void* stream);

static inline u32 bswap32(u32 v) {
#ifdef PORT
    return v;  // little-endian host: the value is already in stream order
#else
    return (v >> 24) | ((v >> 8) & 0xFF00) | ((v << 8) & 0xFF0000) | (v << 24);
#endif
}

// Writes `count` bits of `value` (big-endian) into the stream.
static void write_bits(void* stream, u32 value, u32 count) {
    u32 pos = *(u32*)((char*)stream + 0x10);
    u32 cap = *(u32*)((char*)stream + 8);
    u8* buf = *(u8**)((char*)stream + 4);
    u32 srcBit = 0;
    u32 remain = count;
    u8* src;

    if (pos + count > cap) {
        return;
    }
    value = bswap32(value);
    src = (u8*)&value;
    while (remain != 0) {
        u32 n = 8 - (srcBit & 7);
        u32 m, dstByte, srcByte, bits;
        if (remain < n) {
            n = remain;
        }
        m = 8 - (pos & 7);
        if (n < m) {
            m = n;
        }
        n = m;
        dstByte = pos >> 3;
        srcByte = srcBit >> 3;
        if (n == 8) {
            buf[dstByte] = 0;
        } else {
            buf[dstByte] &= ~(((1u << n) - 1) << (pos & 7));
        }
        if (n == 8) {
            bits = src[srcByte];
        } else {
            bits = ((1u << n) - 1) & ((s32)src[srcByte] >> (srcBit & 7));
        }
        buf[dstByte] |= bits << (pos & 7);
        srcBit += n;
        pos += n;
        remain -= n;
    }
    *(u32*)((char*)stream + 0x10) = pos;
}

void fn_1_DFC24(void* self) {
    typedef u32 (*Fn30)(void*);
    typedef void (*Fn34)(void*, s32);
    u32** vtable = *(u32***)((char*)self + 4);

    if (((Fn30)vtable[0x30 / 4])(self) & 0xFF) {
        // non-zero result: nothing else to do
    } else {
        ((Fn34)vtable[0x34 / 4])(self, 0);
    }
    fn_1_CFF2C(self);
}

void fn_1_DFC84(void* self, void* stream) {
    fn_1_D0128(self, stream);
    write_bits(stream, *(u32*)((char*)self + 0xD0), 2);
}
}
