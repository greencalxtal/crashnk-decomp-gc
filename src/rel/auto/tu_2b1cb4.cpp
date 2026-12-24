// main_rel unit .text 0x2B1CB4..0x2B2008: fills a 0x48-byte record from a copy of
// the input record `a`, derives the per-axis cell range from the source block at
// src+0x24..0x40 and the scale at sub+0xC (four floor() pairs), then stores the
// bit-length clamp (0..24) at dst+8. Equivalent C, not matching: the retail loops
// are unrolled by four and their overlapping stores are reproduced by the plain
// per-element loop. The max-of-diffs value kept in r28 in retail is never read,
// so it is dropped (keeping it in C was tried: mwcc removes it, no match gain). Struct and function names are placeholders (Havok, no source).

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

extern "C" {
double floor(double x);
}

struct Buf48 {
    u8 data[0x48];
};

static inline s32 &W(void *p, u32 off) { return *(s32 *)((u8 *)p + off); }
static inline f32 &F(void *p, u32 off) { return *(f32 *)((u8 *)p + off); }

static u32 bitlen(u32 x) {
    u32 n = 0;
    while (x != 0) {
        x >>= 1;
        n++;
    }
    return n;
}

extern "C" void fn_1_2B1CB4(Buf48 *dst, Buf48 *a, u8 *src, u8 *sub) {
    u8 *d = (u8 *)dst;
    u8 *s = (u8 *)a;
    u32 off;

    // Copy of a: word 0, byte 4 only, words 0x08..0x44.
    W(d, 0x0) = W(s, 0x0);
    d[4] = s[4];
    for (off = 0x8; off <= 0x44; off += 4) {
        W(d, off) = W(s, off);
    }
    W(d, 0x38) = W(src, 0x28) - W(src, 0x24);
    W(d, 0x3c) = W(src, 0x2c);

    // Per-element pairs; the later store at 0x44+4j is overwritten by the
    // next element's store at 0x40+4(j+1), exactly as in retail.
    s32 n = W(src, 0x2c);
    for (s32 j = 0; j < n; j++) {
        W(d, 0x40 + 4 * j) = W(src, 0x30 + 4 * j);
        W(d, 0x44 + 4 * j) = W(src, 0x34 + 4 * j) - W(src, 0x30 + 4 * j);
    }

    // Four cells: lo = floor((src - sub[k]) * scale), hi = floor(...) + 1.
    f32 scale = F(sub, 0xc);
    for (u32 k = 0; k < 4; k++) {
        f32 t0 = F(src, 0xc + 8 * k) - F(sub, 4 * k);
        W(d, 0xc + 8 * k) = (s32)floor((double)(t0 * scale));
        f32 t1 = F(src, 0x10 + 8 * k) - F(sub, 4 * k);
        W(d, 0x10 + 8 * k) = (s32)floor((double)(t1 * scale)) + 1;
    }

    W(d, 0x0) = W(s, 0x0) + 1;
    d[4] = 0;

    // Largest of the three cell spans, then its bit length plus a half-step.
    s32 m = W(d, 0x10) - W(d, 0xc);
    s32 m1 = W(d, 0x18) - W(d, 0x14);
    if (m < m1) {
        m = m1;
    }
    s32 m2 = W(d, 0x20) - W(d, 0x1c);
    if (m < m2) {
        m = m2;
    }
    u32 bl = bitlen((u32)m);
    s32 v = m + (s32)(bl >= 4 ? (1u << (bl - 4)) : 0u);
    s32 b = (s32)bitlen((u32)v);
    W(d, 0x8) = b > 0x18 ? 0x18 : b;
}
