// REL unit .text 0x637F0..0x63F7C (from tu_061b60).
//
// Mixed helpers of a compressed-sample decoder:
// fn_1_637F0 reads an n-bit little-endian bit field out of a stream and maps
// it linearly into a float range, fn_1_639E4 initialises a sample object from
// a settings record (mode-dependent fields, normalised orientation vector,
// matrix through fn_1_61AB4), fn_1_63F6C is a predicate on a stream field.
//
// Names are local placeholders: only offsets, call targets and constants are
// verified from retail.

typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

#include "fake_tgmath.h"

extern "C" {
extern float lbl_1_rodata_14798;  // 0.0f
extern float lbl_1_rodata_1479C;  // 1.0f
extern float lbl_1_rodata_147F0;  // 255.0f
extern float lbl_1_rodata_147F4;  // 0.003921569f (1/255)
extern void* lbl_1_bss_28B0;

void fn_1_61AB4(float* out, const float* in);
void fn_1_C2838(void* dst, void* src);
void* fn_1_57480(void* arg);
void* fn_1_57474(void* arg);
float fn_1_57534(void* arg);

struct BitStream {
    u32 pad0;
    u8* data;   // 0x04
    u32 pad8;
    u32 pos;    // 0x0C
    u32 limit;  // 0x10
};

bool fn_1_63F6C(const void* self) {
    return *(const u32*)((const char*)self + 0xB8) != 0;
}

// Every retail caller passes 8 or 16 bits, so the field fits in a word (the
// retail buffer is four bytes wide).
f32 fn_1_637F0(BitStream* stream, u32 nbits, f32 lo, f32 hi) {
    u32 raw;
    if (stream->pos + nbits > stream->limit) {
        raw = 0;
    } else {
        raw = 0;
        for (u32 i = 0; i < nbits; i++) {
            u32 bit = stream->pos + i;
            raw |= ((stream->data[bit >> 3] >> (bit & 7)) & 1) << i;
        }
        stream->pos += nbits;
    }
    f32 max = (f32)(int)((1u << nbits) - 1);
    f32 step = (hi - lo) / max;
    f32 value = (f32)raw * step;
    return value + lo;
}

// Sample initialiser: `s` is the object, `a` the settings record whose
// +0x78 word points at the mode-dependent config block `c`.
void fn_1_639E4(char* s, char* a) {
    char* c = *(char**)(a + 0x78);
    int mode = *(int*)(c + 0x3E0);

    *(u8*)(s + 0x20) = (*(u32*)(a + 0x38) >> 1) & 1;
    *(u32*)(s + 0x24) = *(u32*)(a + 0xDC);
    *(u8*)(s + 0x28) = *(u8*)(c + 0x402);
    *(u8*)(s + 0x29) = *(u8*)(c + 0x451);
    *(u8*)(s + 0x2A) = *(u8*)(c + 0x450);
    *(u8*)(s + 0x30) = *(u8*)(c + 0x428);
    *(u8*)(s + 0x31) = mode == 7;
    *(u8*)(s + 0x32) = *(u8*)(c + 0x429);
    *(u8*)(s + 0x33) = mode == 0xB;
    *(u8*)(s + 0x34) = mode == 9;
    *(u8*)(s + 0x35) = *(u8*)(s + 0x34) ? *(u8*)(c + 0x505) : 0;
    *(u8*)(s + 0x36) = mode == 0xD;
    *(u8*)(s + 0x37) = *(float*)(c + 0x550) > lbl_1_rodata_14798;
    *(u8*)(s + 0x38) = *(float*)(c + 0x4C8) > lbl_1_rodata_14798;
    *(float*)(s + 0x3C) = *(float*)(c + 0x42C);
    *(float*)(s + 0x84) = *(float*)(a + 0x64);
    *(u8*)(s + 0x40) = mode == 4;
    if (*(u8*)(s + 0x40)) {
        *(u8*)(s + 0x41) = mode == 4 && *(float*)(c + 0x490) > lbl_1_rodata_14798;
        *(u8*)(s + 0x42) = *(u8*)(c + 0x495);
        *(float*)(s + 0x44) = *(float*)(c + 0x498);
    } else {
        *(u8*)(s + 0x41) = 0;
        *(u8*)(s + 0x42) = 0;
        *(float*)(s + 0x44) = lbl_1_rodata_14798;
    }
    *(u8*)(s + 0x48) = mode == 5 || mode == 6;
    *(float*)(s + 0x4C) = *(float*)(a + 0x5C);
    *(float*)(s + 0x50) = *(float*)(a + 0x6C);
    *(u32*)(s + 0x0C) = *(u32*)(a + 0x10);
    *(u32*)(s + 0x10) = *(u32*)(a + 0x14);
    *(u32*)(s + 0x14) = *(u32*)(a + 0x18);

    // Orientation vector: copy, normalise, keep the length at +0x6C.
    char* m = *(char**)(c + 0x2C);
    m = *(char**)m;
    u32 wx = *(u32*)(m + 0x40);
    u32 wy = *(u32*)(m + 0x44);
    u32 wz = *(u32*)(m + 0x48);
    *(u32*)(s + 0x54) = wx;
    *(u32*)(s + 0x58) = wy;
    *(u32*)(s + 0x5C) = wz;
    *(u32*)(s + 0x60) = *(u32*)(s + 0x54);
    *(u32*)(s + 0x64) = *(u32*)(s + 0x58);
    *(u32*)(s + 0x68) = *(u32*)(s + 0x5C);

    f32 x = *(float*)(s + 0x60);
    f32 y = *(float*)(s + 0x64);
    f32 z = *(float*)(s + 0x68);
    f32 xx = x * x;
    f32 yy = y * y;
    f32 zz = z * z;
    f32 xy = xx + yy;
    f32 len2 = zz + xy;
    f32 len = sqrtf(len2);
    if (len != lbl_1_rodata_14798) {
        f32 inv = lbl_1_rodata_1479C / len;
        *(float*)(s + 0x60) *= inv;
        *(float*)(s + 0x64) *= inv;
        *(float*)(s + 0x68) *= inv;
    } else {
        len = lbl_1_rodata_1479C;
    }
    *(float*)(s + 0x6C) = len;

    // Basis matrix from the +0x94 sub-object, rotated by fn_1_61AB4. Only the
    // +8..+15 half (mat) is written; fn_1_61AB4 reads in[0] and in[4..7].
    float out[4];
    float mat[16];
    char* q = *(char**)(c + 0x2C);
    q = *(char**)q;
    q = *(char**)(q + 0x94);
    f32 f4 = *(float*)(q + 0x40);
    f32 f3 = *(float*)(q + 0x50);
    f32 f2 = *(float*)(q + 0x54);
    f32 f1 = *(float*)(q + 0x58);
    f32 f0 = *(float*)(q + 0x5C);
    mat[0] = f4;
    mat[4] = f3;
    mat[5] = f2;
    mat[6] = f1;
    mat[7] = f0;
    mat[8] = f4;
    mat[12] = f3;
    mat[13] = f2;
    mat[14] = f1;
    mat[15] = f0;
    fn_1_61AB4(out, &mat[8]);
    *(float*)(s + 0x70) = out[0];
    *(float*)(s + 0x74) = out[1];
    *(float*)(s + 0x78) = out[2];
    *(float*)(s + 0x7C) = out[3];

    char* r = *(char**)(c + 0x2C);
    r = *(char**)r;
    f32 g0 = *(float*)(r + 0x74) * *(float*)(r + 0x24);
    g0 = *(float*)(r + 0x70) * *(float*)(r + 0x20) + g0;
    g0 = *(float*)(r + 0x78) * *(float*)(r + 0x28) + g0;
    *(float*)(s + 0x80) = g0;

    fn_1_C2838(*(void**)(s + 0x88), *(void**)(a + 0x88));

    *(u8*)(s + 0x98) = *(u32*)(a + 0x8C) != 0;
    *(u8*)(s + 0x99) = *(u32*)(a + 0x90) != 0;
    *(u8*)(s + 0x9A) = *(u32*)(a + 0xA0) != 0;
    *(u8*)(s + 0x9B) = *(u32*)(a + 0x94) != 0;
    *(u8*)(s + 0x9C) = *(u32*)(a + 0x98) != 0;
    *(u8*)(s + 0xB2) = *(u32*)(a + 0x140) != 0;

    u32 flag = 0;
    if (*(u8*)(s + 0xB2)) {
        char* g = *(char**)&lbl_1_bss_28B0;
        if (*(int*)(g + 0x17C) != 0x14) {
            flag = 1;
        }
    }
    *(u8*)(s + 0xB1) = flag;

    *(u8*)(s + 0xB3) = *(u8*)(a + 0x150);
    *(u8*)(s + 0xB4) = *(u8*)(a + 0x151);
    *(u32*)(s + 0xB8) = *(u32*)(a + 0x154);
    *(u8*)(s + 0x9D) = *(u32*)(a + 0x9C) != 0;
    *(u8*)(s + 0xA8) = *(u8*)(a + 0xBC);
    *(u32*)(s + 0xA0) = *(u32*)(a + 0xB4);
    *(float*)(s + 0xA4) = *(float*)(a + 0xB8);
    *(u8*)(s + 0xB0) = *(u8*)(a + 0xC8);
    *(float*)(s + 0xAC) = *(float*)(a + 0xC4);

    *(void**)(s + 0x8C) = fn_1_57480(a);
    *(void**)(s + 0x90) = fn_1_57474(a);

    f32 t = fn_1_57534(a);
    *(float*)(s + 0x94) = (f32)(int)(lbl_1_rodata_147F0 * t) * lbl_1_rodata_147F4;

    *(float*)(s + 0xBC) = *(float*)(a + 0x168);
    *(u8*)(s + 0xC0) = *(u32*)(a + 0x158) != 0;
    if (*(u8*)(s + 0xC0)) {
        *(u32*)(s + 0xC4) = *(u8*)(*(char**)(a + 0x158) + 8);
    }
    *(u32*)(s + 0xC8) = *(u32*)(a + 0xE8);
    *(u32*)(s + 0xCC) = *(u32*)(a + 0xE0);
    *(u32*)(s + 0xD0) = *(u32*)(a + 0xE4);
    *(u32*)(s + 0xD4) = *(u32*)(a + 0x130);
    *(u32*)(s + 0xD8) = *(u32*)(a + 0x134);
    *(u32*)(s + 0xDC) = *(u32*)(a + 0x12C);
}
}
