// REL unit .text 0x28838..0x28F94 (cold): fn_1_28838, which reads a 4-bit
// event index from the bit stream, reads a clamped 3-vector with fn_1_28A70,
// adds the reference vector from fn_1_AE61C and posts the event through
// fn_1_1031B8; and fn_1_28A70, the bit-stream dequantiser (three values of
// `bits` bits each, mapped back linearly to [lo, hi]).
//
// Bit stream (reader layout): buffer +0x4, position in bits +0xC, capacity in
// bits +0x10. A field is read only if it fits, otherwise it reads as zero.
//
// EQUIVALENT (docs/EQUIVALENT.md): retail reads the bits in byte-wide chunks
// through a byte-swapped stack word. Here the same bits are read one at a
// time in the same order, so no byte order is assumed.

#pragma fp_contract off

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

#define W(p, o) (*(u32*)((u8*)(p) + (o)))
#define P(p, o) (*(void**)((u8*)(p) + (o)))

extern "C" void fn_1_AE61C(f32* out, void* obj);
extern "C" void fn_1_28A70(void* bs, f32* out, s32 bits, f32 lo, f32 hi);
extern "C" char* fn_1_27E34(s32 idx);
extern "C" s32 fn_1_1031B8(void* mgr, char* name, void* pos, s32 a, s32 b, f32 f1, f32 f2);
extern "C" void* lbl_1_bss_28B0;
extern "C" void* lbl_1_bss_43CDC;
extern "C" f32 lbl_1_rodata_14120;
extern "C" f32 lbl_1_rodata_14124;
extern "C" f32 lbl_1_rodata_14128;
extern "C" f32 lbl_1_rodata_1412C;

// reads `bits` bits, LSB first, from the bit position and advances it
static u32 get_bits(void* bs, s32 bits) {
    u8* buf = *(u8**)((u8*)bs + 0x4);
    u32 pos = W(bs, 0xC);
    u32 v = 0;
    s32 i;
    for (i = 0; i < bits; i++) {
        u32 p = pos + i;
        v |= (u32)((buf[p >> 3] >> (p & 7)) & 1) << i;
    }
    W(bs, 0xC) = pos + bits;
    return v;
}

// kept out of line: retail calls fn_1_28A70 from fn_1_28838
#pragma dont_inline on
extern "C" void fn_1_28A70(void* bs, f32* out, s32 bits, f32 lo, f32 hi) {
    f32 scale = (hi - lo) / (f32)((1u << bits) - 1);
    s32 i;
    for (i = 0; i < 3; i++) {
        u32 q = 0;
        if (W(bs, 0xC) + bits <= W(bs, 0x10)) {
            q = get_bits(bs, bits);
        }
        out[i] = (f32)q * scale + lo;
    }
}
#pragma dont_inline reset

extern "C" void fn_1_28838(void* unused, void* bs) {
    f32 base[3];
    f32 val[3];
    f32 pos[3];
    u32 idx = 0;
    s32 i;
    fn_1_AE61C(base, P(lbl_1_bss_28B0, 0x17C));
    fn_1_28A70(bs, val, 16, lbl_1_rodata_14120, lbl_1_rodata_14124);
    for (i = 0; i < 3; i++) {
        pos[i] = val[i] + base[i];
    }
    if (W(bs, 0xC) + 4 <= W(bs, 0x10)) {
        idx = get_bits(bs, 4);
    }
    fn_1_1031B8(lbl_1_bss_43CDC, fn_1_27E34((s32)idx), pos, 0, 0,
                lbl_1_rodata_14128, lbl_1_rodata_1412C);
}
