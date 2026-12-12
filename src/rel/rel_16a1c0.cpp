// REL unit .text 0x16A1C0..0x16A208: returns whether the float from
// fn_1_17176C(arg1, self+0xC) is below the square of the float at
// self+0x18 (the mfcr sign-bit idiom for the float compare).
// Names are placeholders: only offsets and callees are verified from
// the retail code.
typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;
typedef float f32;

extern "C" f32 fn_1_17176C(s32 arg1, void* out);

extern "C" u32 fn_1_16A1C0(void* self, s32 arg1) {
    f32 v = fn_1_17176C(arg1, (char*)self + 0xC);
    f32 t = *(f32*)((char*)self + 0x18);
    return (u32)(v < t * t);
}
