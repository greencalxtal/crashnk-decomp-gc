// REL unit .text 0x2EC5C..0x2F4FC: fn_1_2EC5C writes an object's state to a
// bit stream (position relative to fn_1_AE61C, quaternion, one flag), and
// fn_1_2EDA4 quantises the quaternion: -q[3], then q[0..2].
//
// EQUIVALENT: see include/rel/bitwriter.h.

#include "rel/bitwriter.h"

#pragma fp_contract off

typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

#define F(p, o) (*(f32*)((u8*)(p) + (o)))

extern "C" void fn_1_AE61C(f32* out, void* obj);
extern "C" void fn_1_28194(void* bs, f32* v, int bits, f32 lo, f32 hi);
extern "C" u32 __cvt_fp2unsigned(double f);
extern "C" void* lbl_1_bss_27C0;

extern "C" void fn_1_2EDA4(BitWriter* bs, f32* q, int bits, f32 lo, f32 hi);

#define MIN_(a, b) ((a) < (b) ? (a) : (b))
#define MAX_(a, b) ((a) > (b) ? (a) : (b))

// clamps x to [lo, hi], scales it to 0..maxq and writes it
static inline void quant_put(BitWriter* bs, f32 x, f32 lo, f32 hi, f32 scale, int bits) {
    write_bits(bs, __cvt_fp2unsigned((MAX_(MIN_(x, hi), lo) - lo) * scale), bits);
}

extern "C" void fn_1_2EC5C(void* self, BitWriter* bs) {
    f32 v[3];
    f32 ref[3];
    v[0] = F(self, 0xC);
    v[1] = F(self, 0x10);
    v[2] = F(self, 0x14);
    fn_1_AE61C(ref, *(void**)((u8*)lbl_1_bss_27C0 + 0x50));
    v[0] -= ref[0];
    v[1] -= ref[1];
    v[2] -= ref[2];
    fn_1_28194(bs, v, 0x10, -2500.0f, 2500.0f);
    fn_1_2EDA4(bs, &F(self, 0x20), 8, -1.0f, 1.0f);
    write_flag(bs, *((u8*)self + 0x30));
}

extern "C" void fn_1_2EDA4(BitWriter* bs, f32* q, int bits, f32 lo, f32 hi) {
    f32 maxq = (f32)((1 << bits) - 1);
    f32 scale = maxq / (hi - lo);
    quant_put(bs, -q[3], lo, hi, scale, bits);
    quant_put(bs, q[0], lo, hi, scale, bits);
    quant_put(bs, q[1], lo, hi, scale, bits);
    quant_put(bs, q[2], lo, hi, scale, bits);
}
