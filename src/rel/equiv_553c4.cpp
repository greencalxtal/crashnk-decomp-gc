// REL unit .text 0x553C4..0x55648 (hot census functions, front end): the
// bit-stream writer helper fn_1_553C4. It writes (n-1) bits of a scaled
// float value into the bit buffer at +4 (capacity +8, position +0x10), then
// the sign bit of the original value.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same bit layout, field
// offsets and conversions as retail; mwcc expands the bit copy differently.
//
// Every call argument count and every field offset below was read from the
// retail disassembly (build/GCNE7D/main_rel/asm/auto/tu_053774.s).

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

#define U8(p, off) (*(u8*)((u8*)(p) + (off)))
#define U32(p, off) (*(u32*)((u8*)(p) + (off)))

extern "C" u32 __cvt_fp2unsigned(f32 f);

static u32 bswap32(u32 v) {
    return ((v & 0xFF) << 24) | ((v & 0xFF00) << 8) | ((v & 0xFF0000) >> 8) |
           (v >> 24);
}

// 0x553C4: write n bits of f1 (clamped to f2, magnitude) and the sign bit.
extern "C" void fn_1_553C4(void* self, s32 n, f32 f1, f32 f2) {
    u8 src[4];
    s32 sign = (f1 > 0.0f);
    u32 pos;
    u32 n1;
    u32 value;
    u32 i;

    f1 = f1 * (sign ? 1.0f : -1.0f);
    if (f1 >= f2)
        f1 = f2;
    {
        u32 mask = (1u << (n - 1)) - 1;
        f32 scale = (f32)mask / f2;
        value = (u32)(f1 * scale);
    }
    pos = U32(self, 0x10);
    n1 = (u32)(n - 1);
    if (pos + n1 <= U32(self, 8)) {
        u32 v = bswap32(value);
        src[0] = (u8)(v >> 24);
        src[1] = (u8)(v >> 16);
        src[2] = (u8)(v >> 8);
        src[3] = (u8)v;
        for (i = 0; i < n1; i++) {
            u32 bit = (src[i >> 3] >> (7 - (i & 7))) & 1;
            u32 d = pos + i;
            u8* p = (u8*)*(void**)((u8*)self + 4) + (d >> 3);
            if (bit)
                *p |= (u8)(1 << (7 - (d & 7)));
            else
                *p &= (u8)~(1 << (7 - (d & 7)));
        }
        U32(self, 0x10) = pos + n1;
    }
    pos = U32(self, 0x10);
    if (pos + 1 <= U32(self, 8)) {
        u8* p;
        U32(self, 0x10) = pos + 1;
        p = (u8*)*(void**)((u8*)self + 4) + (pos >> 3);
        if (sign)
            *p |= (u8)(1 << (7 - (pos & 7)));
        else
            *p &= (u8)~(1 << (7 - (pos & 7)));
    }
}
