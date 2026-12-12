// REL unit .text 0x2288FC..0x228AD0.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
//
// Wraps a scaled time value into [0, arg0->0x20 * arg0->0x24) and converts it
// into a 3D vector. The raw value is 1e-9f * (u32)arg1's vtable slot 0x5C
// (a 64-bit counter, only its low word kept) * arg0->0x28; negative values are
// wrapped up with (+1) * period, others down with the truncated quotient.
// The wrapped value splits into an integer part vi, then
// x = (vi % 0x20) / 0x20, y = -(vi / 0x20) / 0x24, z = 0.0f; the vector is
// handed to fn_800A6E80 with the matrix at arg0->0x38 + lbl_8023973C->0x8.
// The double conversions use the 2^52 magic constant.
// Names are local placeholders: only offsets, call targets and constants are
// verified from retail.

typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef signed int s32;
typedef float f32;
typedef double f64;

extern "C" {
void fn_800A6E80(void* m, void* v);
extern f32 lbl_1_rodata_179A8;
extern f32 lbl_1_rodata_179AC;
extern f64 lbl_1_rodata_179B0;
extern u8 lbl_8023973C[];
}

struct V3 {
    f32 x;  // 0x00
    f32 y;  // 0x04
    f32 z;  // 0x08
};

struct Vt1 {
    u8 pad00[0x5C];
    u64 (*m5C)(void* self);  // 0x5C
};

struct Arg1 {
    Vt1* vt;  // 0x00
};

struct Arg0 {
    u8 pad00[0x20];
    s32 i20;   // 0x20
    s32 i24;   // 0x24
    f32 f28;   // 0x28
    u8 pad2C[0xC];
    u8* p38;   // 0x38
};

extern "C" void fn_1_2288FC(Arg0* arg0, Arg1* arg1) {
    f32 t = 1e-9f * (f32)(u32)arg1->vt->m5C(arg1) * arg0->f28;
    s32 n = arg0->i20 * arg0->i24;
    f32 v;
    if (t < lbl_1_rodata_179AC) {
        v = t + (f32)(((s32)(-t / (f32)n) + 1) * n);
    } else {
        v = t - (f32)((s32)(t / (f32)n) * n);
    }
    s32 vi = (s32)v;
    s32 q = vi / arg0->i20;
    V3 vec;
    vec.z = lbl_1_rodata_179AC;
    vec.y = -(f32)q / (f32)arg0->i24;
    vec.x = (f32)(vi % arg0->i20) / (f32)arg0->i20;
    fn_800A6E80(arg0->p38 + *(s32*)(lbl_8023973C + 8), &vec);
}
