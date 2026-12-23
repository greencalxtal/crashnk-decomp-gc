#ifndef REL_VV_STENCIL_H
#define REL_VV_STENCIL_H

// Stencil shadow manager (REL .text 0x230868..0x2315E0). Names are
// placeholders: only offsets, constants and call targets are verified.
typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;
typedef float f32;

struct SsVec4 {
    f32 x, y, z, w;
    void set(f32 a, f32 b, f32 c, f32 d) {
        x = a;
        y = b;
        z = c;
        w = d;
    }
    void copy(const SsVec4& o) {
        x = o.x;
        y = o.y;
        z = o.z;
        w = o.w;
    }
} __attribute__((aligned(16)));

struct SsEntry {
    void* obj;  // 0x0
    u8 flag;    // 0x4
    u32 f8;     // 0x8
    u32 fC;     // 0xC
};

extern "C" {
void fn_1_236A84(void* array, s32 count, s32 size);
void fn_1_236F64(void* data, s32 bytes, s32 align);
extern const f32 lbl_1_rodata_17A50;  // 0.0f
extern const f32 lbl_1_rodata_17A68;  // 1.0f
extern const double lbl_1_rodata_17A58;  // 0.5
extern const double lbl_1_rodata_17A60;  // 3.0
}

// Havok-style array; the top bit of cap marks storage it does not own.
struct SsArray {
    SsEntry* data;  // 0x0
    s32 size;       // 0x4
    u32 cap;        // 0x8

    void release() {
        if (!(cap & 0x80000000)) fn_1_236F64(data, cap << 4, 4);
    }
    SsEntry* grow() {
        s32 old = size;
        s32 cur = cap & 0x7FFFFFFF;
        s32 need = old + 1;
        if (cur < need) fn_1_236A84(this, (need > cur ? need : cur) << 1, 16);
        size = need;
        return &data[old];
    }
};

struct SsManager {
    void* f0;       // 0x00
    u8 f4;          // 0x04
    s32 f8;         // 0x08
    s32 fC;         // 0x0C
    SsVec4 v10;     // 0x10
    void* f20;      // 0x20
    void* f24;      // 0x24
    void* f28;      // 0x28
    void* f2C;      // 0x2C
    SsVec4 v30;     // 0x30
    SsVec4 dir;     // 0x40: v30 with xyz normalised
    f32 f50;        // 0x50
    f32 f54;        // 0x54
    f32 f58;        // 0x58
    f32 f5C;        // 0x5C
    s32 f60;        // 0x60
    void* f64;      // 0x64
    SsArray arr;    // 0x68
    void* f74;      // 0x74
};

// fake_tgmath's sqrtf, on the retail constants.
static inline f32 ssSqrt(f32 x) {
    volatile f32 y;
    if (x > lbl_1_rodata_17A50) {
        double g = __frsqrte((double)x);
        g = lbl_1_rodata_17A58 * g * (lbl_1_rodata_17A60 - g * g * x);
        g = lbl_1_rodata_17A58 * g * (lbl_1_rodata_17A60 - g * g * x);
        g = lbl_1_rodata_17A58 * g * (lbl_1_rodata_17A60 - g * g * x);
        y = (f32)(x * g);
        return y;
    }
    return x;
}

static inline void ssNormalise(SsVec4* v) {
    f32 len = ssSqrt(v->x * v->x + v->y * v->y + v->z * v->z);
    if (lbl_1_rodata_17A50 != len) {
        f32 inv = lbl_1_rodata_17A68 / len;
        v->x *= inv;
        v->y *= inv;
        v->z *= inv;
    }
}

#endif
