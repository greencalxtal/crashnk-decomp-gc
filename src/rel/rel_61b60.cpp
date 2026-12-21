// REL unit .text 0x61B60..0x62AC0 (unidentified race code: stream decoder).
//
// fn_1_61B60 reads a weapon/sample record from a bit stream into `self`:
// a run of single-bit flags (inlined bit reader), then bit fields through
// fn_1_35188 / fn_1_34F94 (integers) and fn_1_637F0 (range-mapped floats),
// two vectors through fn_1_28A70 / fn_1_63194 (the second is normalised, its
// length kept at +0x6C), a matrix part through fn_1_62AC0 and the signed
// scaled float reader fn_1_62868 (n-1 magnitude bits + sign bit).
// When lbl_1_bss_28B0+0x180 == 1 the record is bracketed by
// fn_1_DFC8 / fn_1_E044 with the global at lbl_1_bss_34B8.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_061b60.s).

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned long u32;
typedef signed long s32;
typedef float f32;

#include "fake_tgmath.h"

struct BitStream {
    u8 pad0[4];
    u8* data;  // 0x04
    u8 pad8[4];
    u32 bit;   // 0x0C
    u32 cap;   // 0x10
};

struct Game {
    u8 pad0[0x17C];
    s32 v17C;
    s32 v180;
};

static inline u8* B(void* p, u32 off) { return (u8*)p + off; }
template <typename T> static inline T& A(void* p, u32 off) { return *(T*)B(p, off); }

extern "C" {
extern Game* lbl_1_bss_28B0;
extern s32 lbl_1_bss_34B8;
extern volatile f32 lbl_1_rodata_14798;
extern volatile f32 lbl_1_rodata_1479C;
extern volatile f32 lbl_1_rodata_147A0;
extern volatile f32 lbl_1_rodata_147B8;
extern volatile f32 lbl_1_rodata_147BC;
extern volatile f32 lbl_1_rodata_147C0;
extern volatile f32 lbl_1_rodata_147C4;
extern volatile f32 lbl_1_rodata_147C8;
extern volatile f32 lbl_1_rodata_147E0;
extern volatile f32 lbl_1_rodata_147E4;

void fn_1_28A70(BitStream* s, void* out, u32 len, f32 a, f32 b);
s32 fn_1_34F94(BitStream* s, u32 nbits);
s32 fn_1_35188(BitStream* s, u32 nbits);
void fn_1_62AC0(BitStream* s, void* out, u32 len, f32 a, f32 b);
void fn_1_63194(BitStream* s, void* out, u32 len, f32 a);
f32 fn_1_637F0(BitStream* s, u32 nbits, f32 lo, f32 hi);
void fn_1_AE61C(f32* out, s32 arg);
void fn_1_C1F24(s32 arg, BitStream* s);
void fn_1_DFC8(s32 arg, void* self, BitStream* s);
void fn_1_E044(s32 arg, void* self, BitStream* s);
f32 fn_1_62868(BitStream* s, u32 nbits, f32 scale);
}

static inline bool read1(BitStream* s) {
    u32 pos = s->bit;
    if (pos + 1 > s->cap)
        return 0;
    s->bit = pos + 1;
    return ((1 << (pos & 7)) & s->data[pos >> 3]) != 0;
}

extern "C" void fn_1_61B60(void* self, BitStream* s) {
    s32 saved = 0;
    if (lbl_1_bss_28B0->v180 == 1) {
        saved = lbl_1_bss_34B8;
        fn_1_DFC8(lbl_1_bss_34B8, self, s);
    }
    A<u8>(self, 0x20) = read1(s);
    A<u8>(self, 0x34) = read1(s);
    A<u8>(self, 0x35) = read1(s);
    A<u8>(self, 0x36) = read1(s);
    A<u8>(self, 0x30) = read1(s);
    A<u8>(self, 0x31) = read1(s);
    A<u8>(self, 0x32) = read1(s);
    A<u8>(self, 0x37) = read1(s);
    A<u8>(self, 0x38) = read1(s);
    A<u8>(self, 0x48) = read1(s);
    A<u8>(self, 0x40) = read1(s);
    A<u8>(self, 0x41) = read1(s);
    A<u8>(self, 0x42) = read1(s);
    A<u8>(self, 0x33) = read1(s);
    A<u8>(self, 0x98) = read1(s);
    A<u8>(self, 0x99) = read1(s);
    A<u8>(self, 0x9A) = read1(s);
    A<u8>(self, 0x9B) = read1(s);
    A<u8>(self, 0x9C) = read1(s);
    A<u8>(self, 0x9D) = read1(s);
    A<u8>(self, 0xB2) = read1(s);
    A<u8>(self, 0xB1) = A<u8>(self, 0xB2) != 0 && lbl_1_bss_28B0->v17C != 0x14;
    A<u8>(self, 0xB3) = read1(s);
    A<u8>(self, 0xB4) = read1(s);
    A<u8>(self, 0xC0) = read1(s);
    A<u8>(self, 0xA8) = read1(s);
    A<u8>(self, 0xB0) = read1(s);
    A<u8>(self, 0x28) = read1(s);
    A<u8>(self, 0x29) = read1(s);
    A<u8>(self, 0x2A) = read1(s);
    fn_1_35188(s, 3);
    A<s32>(self, 0xB8) = fn_1_35188(s, 4);
    A<s32>(self, 0x24) = fn_1_35188(s, 4);
    A<s32>(self, 0x2C) = fn_1_35188(s, 8);
    A<f32>(self, 0xBC) = fn_1_637F0(s, 8, lbl_1_rodata_14798, lbl_1_rodata_147B8);
    if (A<u8>(self, 0xC0) != 0)
        A<s32>(self, 0xC4) = fn_1_34F94(s, 0x10);
    if (A<u8>(self, 0x40) != 0)
        A<f32>(self, 0x44) = fn_1_637F0(s, 8, lbl_1_rodata_14798, lbl_1_rodata_147BC);
    else
        A<f32>(self, 0x44) = lbl_1_rodata_14798;
    A<f32>(self, 0x4C) = fn_1_637F0(s, 8, lbl_1_rodata_147C0, lbl_1_rodata_1479C);
    A<f32>(self, 0x50) = fn_1_637F0(s, 8, lbl_1_rodata_14798, lbl_1_rodata_1479C);

    volatile f32 off2[3];
    f32 off[3];
    fn_1_AE61C(off, lbl_1_bss_28B0->v17C);
    off2[0] = off[0];
    off2[1] = off[1];
    off2[2] = off[2];
    fn_1_28A70(s, B(self, 0xC), 0x18, lbl_1_rodata_147C4, lbl_1_rodata_147A0);
    A<f32>(self, 0x0C) = A<f32>(self, 0x0C) + off2[0];
    A<f32>(self, 0x10) = A<f32>(self, 0x10) + off2[1];
    A<f32>(self, 0x14) = A<f32>(self, 0x14) + off2[2];
    fn_1_63194(s, B(self, 0x54), 0x10, lbl_1_rodata_147C8);
    A<u32>(self, 0x60) = A<u32>(self, 0x54);
    A<u32>(self, 0x64) = A<u32>(self, 0x58);
    A<u32>(self, 0x68) = A<u32>(self, 0x5C);
    f32 x = A<f32>(self, 0x60);
    f32 y = A<f32>(self, 0x64);
    f32 z = A<f32>(self, 0x68);
    f32 xx = x * x;
    f32 yy = y * y;
    f32 zz = z * z;
    f32 xy = xx + yy;
    f32 len = sqrtf(zz + xy);
    if (len != lbl_1_rodata_14798) {
        f32 inv = lbl_1_rodata_1479C / len;
        A<f32>(self, 0x60) *= inv;
        A<f32>(self, 0x64) *= inv;
        A<f32>(self, 0x68) *= inv;
    } else {
        len = lbl_1_rodata_1479C;
    }
    A<f32>(self, 0x6C) = len;
    fn_1_62AC0(s, B(self, 0x70), 8, lbl_1_rodata_147C0, lbl_1_rodata_1479C);
    A<f32>(self, 0x80) = fn_1_62868(s, 8, lbl_1_rodata_147E0);
    A<f32>(self, 0x3C) = fn_1_637F0(s, 8, lbl_1_rodata_14798, lbl_1_rodata_147C8);
    A<f32>(self, 0x84) = fn_1_637F0(s, 8, lbl_1_rodata_147C0, lbl_1_rodata_1479C);
    if (A<u8>(self, 0xA8) != 0) {
        A<s32>(self, 0xA0) = fn_1_35188(s, 0x10);
        A<f32>(self, 0xA4) = fn_1_637F0(s, 0x10, lbl_1_rodata_14798, lbl_1_rodata_147E4);
    }
    if (A<u8>(self, 0xB0) != 0)
        A<f32>(self, 0xAC) = fn_1_637F0(s, 0x10, lbl_1_rodata_14798, lbl_1_rodata_147E4);
    A<s32>(self, 0x8C) = fn_1_35188(s, 8);
    A<s32>(self, 0x90) = fn_1_35188(s, 8);
    A<f32>(self, 0x94) = fn_1_637F0(s, 8, lbl_1_rodata_14798, lbl_1_rodata_1479C);
    A<s32>(self, 0xD4) = fn_1_34F94(s, 8);
    A<s32>(self, 0xD8) = fn_1_34F94(s, 8);
    A<s32>(self, 0xCC) = fn_1_34F94(s, 8);
    A<s32>(self, 0xD0) = fn_1_34F94(s, 8);
    A<s32>(self, 0xC8) = fn_1_34F94(s, 8);
    A<s32>(self, 0xDC) = fn_1_34F94(s, 8);
    fn_1_C1F24(A<s32>(self, 0x88), s);
    if (lbl_1_bss_28B0->v180 == 1)
        fn_1_E044(saved, self, s);
}

extern "C" f32 fn_1_62868(BitStream* s, u32 nbits, f32 scale) {
    u32 raw;
    u32 src = s->bit;
    if (nbits + src - 1 > s->cap) {
        raw = 0;
    } else {
        u32 dst = 0;
#ifdef PORT
        u8 tmp[4] = {0, 0, 0, 0};  // byte-order independent
#else
        u32 word = 0;  // retail matching form (big-endian word view)
        u8* tmp = (u8*)&word;
#endif
        u32 left = nbits - 1;
        if ((src & 7) == 0 && (left >> 3) != 0) {
            u32 n = left >> 3;
            u32 si = src >> 3;
            u32 di = 0;
            left &= 7;
            u8* d = tmp;
            while (n--) {
                di++;
                u8 b = s->data[si];
                si++;
                *d = b;
                d++;
            }
            src = si * 8;
            dst = di * 8;
        }
        while (left != 0) {
            u32 db = dst & 7;
            u32 sb = src & 7;
            u32 chunk = 8 - db;
            if (left < chunk)
                chunk = left;
            if (chunk > 8 - sb)
                chunk = 8 - sb;
            u32 bits;
            if (chunk == 8) {
                tmp[dst >> 3] = 0;
                bits = s->data[src >> 3];
            } else {
                tmp[dst >> 3] &= ~(((1u << chunk) - 1) << db);
                bits = (s->data[src >> 3] >> sb) & ((1u << chunk) - 1);
            }
            tmp[dst >> 3] |= bits << db;
            dst += chunk;
            src += chunk;
            left -= chunk;
        }
        s->bit = nbits + s->bit - 1;
#ifdef PORT
        raw = tmp[0] | (tmp[1] << 8) | (tmp[2] << 16) | ((u32)tmp[3] << 24);
#else
        // retail swaps the big-endian buffer word by hand
        raw = (word >> 24) + (((word >> 8) & 0xFF00) + ((word << 8) & 0xFF0000) + (word << 24));
        word = raw;
#endif
    }
    u32 neg = read1(s);
    f32 v = (f32)raw * (scale / (f32)((1 << (nbits - 1)) - 1));
    return v * (neg != 0 ? 1.0f : -1.0f);
}
