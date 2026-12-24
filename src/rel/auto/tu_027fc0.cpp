// REL unit .text 0x27FC0..0x28740 (cold): fn_1_27FC0, the per-frame vector
// writer (the difference of the vector at self+0xC and the reference vector
// from fn_1_AE61C, quantised by fn_1_28194, then the low 4 bits of self+0x1C),
// and fn_1_28194, the bit-stream quantiser: three floats clamped to [lo, hi]
// and written as `bits` bits each, LSB first.
//
// Bit stream (writer layout): buffer +0x4, capacity in bits +0x8, position in
// bits +0x10. A field is written only if it fits; the position then advances.
//
// EQUIVALENT (docs/EQUIVALENT.md): retail copies the bits in byte-wide chunks
// through a byte-swapped stack word. Here the same bits go out one at a time
// in the same order, so the stream bytes are identical and no byte order is
// assumed.

#pragma fp_contract off

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

#define W(p, o) (*(u32*)((u8*)(p) + (o)))
#define F(p, o) (*(f32*)((u8*)(p) + (o)))
#define P(p, o) (*(void**)((u8*)(p) + (o)))

extern "C" void fn_1_AE61C(f32* out, void* obj);
extern "C" void fn_1_28194(void* bs, f32* v, s32 bits, f32 lo, f32 hi);
extern "C" u32 __cvt_fp2unsigned(f64 f);
extern "C" void* lbl_1_bss_27C0;

// writes the low `bits` bits of value, LSB first, at the bit position
static void put_bits(void* bs, u32 value, s32 bits) {
    u8* buf = *(u8**)((u8*)bs + 0x4);
    u32 pos = W(bs, 0x10);
    for (s32 i = 0; i < bits; i++) {
        u32 p = pos + i;
        u8 mask = (u8)(1u << (p & 7));
        if ((value >> i) & 1) {
            buf[p >> 3] |= mask;
        } else {
            buf[p >> 3] &= (u8)~mask;
        }
    }
}

// clamps x to [lo, hi], scales it to 0..maxq and writes `bits` bits if they fit
static void quant_put(void* bs, f32 x, f32 lo, f32 hi, f32 scale, s32 bits) {
    f32 m = x < hi ? x : hi;
    u32 q;
    m = m > lo ? m : lo;
    q = __cvt_fp2unsigned((m - lo) * scale);
    if (W(bs, 0x10) + bits <= W(bs, 0x8)) {
        put_bits(bs, q, bits);
        W(bs, 0x10) += bits;
    }
}

extern "C" void fn_1_28194(void* bs, f32* v, s32 bits, f32 lo, f32 hi) {
    f32 maxq = (f32)((1u << bits) - 1);
    f32 scale = maxq / (hi - lo);
    s32 i;
    for (i = 0; i < 3; i++) {
        quant_put(bs, v[i], lo, hi, scale, bits);
    }
}

extern "C" void fn_1_27FC0(void* self, void* bs) {
    f32 v[3];
    f32 ref[3];
    f32 d[3];
    s32 i;
    v[0] = F(self, 0xC);
    v[1] = F(self, 0x10);
    v[2] = F(self, 0x14);
    fn_1_AE61C(ref, P(lbl_1_bss_27C0, 0x50));
    for (i = 0; i < 3; i++) {
        d[i] = v[i] - ref[i];
    }
    fn_1_28194(bs, d, 0x10, -2500.0f, 2500.0f);
    if (W(bs, 0x10) + 4 <= W(bs, 0x8)) {
        put_bits(bs, W(self, 0x1C), 4);
        W(bs, 0x10) += 4;
    }
}
