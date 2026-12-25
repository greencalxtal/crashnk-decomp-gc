// REL unit .text 0xC7A20..0xC7C14 (weapons: normalized byte write).
//
// fn_1_C7A20 runs the base fn_1_C2BC0(self, stream), clamps self+0x74 to
// [0.0f, (*lbl_1_bss_3ECF0)+0x50], scales it by 255.0f / the upper bound,
// converts to unsigned and writes the byte (byte-swapped, big-endian) into the
// stream at stream+4: bit position stream+0x10, capacity stream+8.
//
// The bit insert is written as the same byte-chunk loop retail uses (n =
// min(remaining, 8 - dst bit, 8 - src bit), clear n destination bits, extract n
// source bits, or them in).
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0c7a20.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed long s32;
typedef float f32;

extern "C" {
void fn_1_C2BC0(void* self, void* stream);
extern void* lbl_1_bss_3ECF0;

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

void fn_1_C7A20(void* self, void* stream) {
    f32 v, maxv, c;

    fn_1_C2BC0(self, stream);
    v = *(f32*)((char*)self + 0x74);
    maxv = *(f32*)((char*)lbl_1_bss_3ECF0 + 0x50);
    c = v < maxv ? v : maxv;
    c = c > 0.0f ? c : 0.0f;
    write_bits(stream, (u32)(c * (255.0f / maxv)), 8);
}
}
