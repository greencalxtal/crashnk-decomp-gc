// Engine unit .text 0x800ADFD8..0x800AE94C: 4-component vector and colour
// helpers (7 functions) - cross products, colour packing/unpacking in six
// channel orders against a min/max clamp, lerp, and two 4x4 transforms.
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

typedef igF32 f32;
typedef igU32 u32;
typedef igS32 s32;

extern "C" {
extern f32 lbl_80239B78[4];   // clamp minimum
extern f32 lbl_80239B88[16];  // clamp maximum (first 4 used)
extern f32 lbl_80239B58[];    // colour basis table
extern f32 lbl_801E7170;      // 1.0f
extern f32 lbl_801E7174;      // 0.0f
}

struct Vec4 {
    f32 x, y, z, w;
};

struct Mat4 {
    f32 m[16];
};

extern "C" void fn_800ADFD8(Vec4* out, Vec4* a, Vec4* b) {
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
    out->w = 1.0f;
}

extern "C" void fn_800AE024(Vec4* out, Vec4* b) {
    f32 az = out->z;
    f32 ax = out->x;
    f32 ay = out->y;
    f32 t = az * b->x - ax * b->z;
    out->x = ay * b->z - az * b->y;
    out->y = t;
    out->z = ax * b->y - ay * b->x;
    out->w = 1.0f;
}

extern "C" s32 fn_800AE070(Vec4* v, u32 format) {
    s32 r = 0;
    f32 x = v->x;
    f32 y = v->y;
    f32 z = v->z;
    f32 w = v->w;
    if (x > lbl_80239B88[0])
        x = lbl_80239B88[0];
    if (y > lbl_80239B88[1])
        y = lbl_80239B88[1];
    if (z > lbl_80239B88[2])
        z = lbl_80239B88[2];
    if (w > lbl_80239B88[3])
        w = lbl_80239B88[3];
    if (x < lbl_80239B78[0])
        x = lbl_80239B78[0];
    if (y < lbl_80239B78[1])
        y = lbl_80239B78[1];
    if (z < lbl_80239B78[2])
        z = lbl_80239B78[2];
    if (w < lbl_80239B78[3])
        w = lbl_80239B78[3];
    switch (format) {
    case 4:
        r = (s32)(255.0f * x + 0.5f) | ((s32)(255.0f * y + 0.5f) << 8) |
            ((s32)(255.0f * z + 0.5f) << 0x10);
        break;
    case 3:
        r = (s32)(255.0f * z + 0.5f) | ((s32)(255.0f * y + 0.5f) << 8) |
            ((s32)(255.0f * x + 0.5f) << 0x10);
        break;
    case 2:
        r = (s32)(255.0f * w + 0.5f) | ((s32)(255.0f * x + 0.5f) << 8) |
            ((s32)(255.0f * y + 0.5f) << 0x10) |
            ((s32)(255.0f * z + 0.5f) << 0x18);
        break;
    case 0:
        r = (s32)(255.0f * w + 0.5f) | ((s32)(255.0f * z + 0.5f) << 8) |
            ((s32)(255.0f * y + 0.5f) << 0x10) |
            ((s32)(255.0f * x + 0.5f) << 0x18);
        break;
    case 1:
        r = ((s32)(255.0f * w + 0.5f) << 0x18) |
            ((s32)(255.0f * z + 0.5f) << 0x10) |
            ((s32)(255.0f * y + 0.5f) << 8) | (s32)(255.0f * x + 0.5f);
        break;
    case 6:
        r = ((s32)(255.0f * w + 0.5f) << 0x18) |
            ((s32)(255.0f * x + 0.5f) << 0x10) |
            ((s32)(255.0f * y + 0.5f) << 8) | (s32)(255.0f * z + 0.5f);
        break;
    }
    return r;
}

extern "C" void fn_800AE3C0(Vec4* v, u32 format, u32 packed) {
    switch (format) {
    case 2:
        v->z = (f32)(packed >> 0x18) / 255.0f;
        v->y = (f32)((igU8)(packed >> 0x10)) / 255.0f;
        v->x = (f32)((igU8)(packed >> 8)) / 255.0f;
        v->w = (f32)((igU8)packed) / 255.0f;
        return;
    case 0:
        v->x = (f32)(packed >> 0x18) / 255.0f;
        v->y = (f32)((igU8)(packed >> 0x10)) / 255.0f;
        v->z = (f32)((igU8)(packed >> 8)) / 255.0f;
        v->w = (f32)((igU8)packed) / 255.0f;
        return;
    case 3:
        v->w = 0.0f;
        v->x = (f32)((igU8)(packed >> 0x10)) / 255.0f;
        v->y = (f32)((igU8)(packed >> 8)) / 255.0f;
        v->z = (f32)((igU8)packed) / 255.0f;
        return;
    case 4:
        v->w = 0.0f;
        v->z = (f32)((igU8)(packed >> 0x10)) / 255.0f;
        v->y = (f32)((igU8)(packed >> 8)) / 255.0f;
        v->x = (f32)((igU8)packed) / 255.0f;
        return;
    case 1:
        v->w = (f32)(packed >> 0x18) / 255.0f;
        v->z = (f32)((igU8)(packed >> 0x10)) / 255.0f;
        v->y = (f32)((igU8)(packed >> 8)) / 255.0f;
        v->x = (f32)((igU8)packed) / 255.0f;
        return;
    case 6:
        v->w = (f32)(packed >> 0x18) / 255.0f;
        v->x = (f32)((igU8)(packed >> 0x10)) / 255.0f;
        v->y = (f32)((igU8)(packed >> 8)) / 255.0f;
        v->z = (f32)((igU8)packed) / 255.0f;
        return;
    default:
        return;
    }
}

extern "C" void fn_800AE710(Vec4* out, Vec4* a, Vec4* b, f32 t) {
    f32 ax = a->x;
    f32 ay = a->y;
    f32 az = a->z;
    f32 aw = a->w;
    out->x = ax + (b->x - ax) * t;
    out->y = ay + (b->y - ay) * t;
    out->z = az + (b->z - az) * t;
    out->w = aw + (b->w - aw) * t;
}

extern "C" void fn_800AE774(Vec4* out, Vec4* v, Mat4* m) {
    f32 x = v->x;
    f32 y = v->y;
    f32 z = v->z;
    f32 w = v->w;
    out->x = w * m->m[0xC] + (z * m->m[8] + (x * m->m[0] + y * m->m[4]));
    out->y = w * m->m[0xD] + (z * m->m[9] + (x * m->m[1] + y * m->m[5]));
    out->z = w * m->m[0xE] + (z * m->m[0xA] + (x * m->m[2] + y * m->m[6]));
    out->w = w * m->m[0xF] + (z * m->m[0xB] + (x * m->m[3] + y * m->m[7]));
}

extern "C" void fn_800AE818(Vec4* out, Vec4* v, Mat4* m) {
    f32 x = v->x;
    f32 y = v->y;
    f32 z = v->z;
    out->x = m->m[0xC] + (z * m->m[8] + (x * m->m[0] + y * m->m[4]));
    out->y = m->m[0xD] + (z * m->m[9] + (x * m->m[1] + y * m->m[5]));
    out->z = m->m[0xE] + (z * m->m[0xA] + (x * m->m[2] + y * m->m[6]));
    out->w = m->m[0xF] + (z * m->m[0xB] + (x * m->m[3] + y * m->m[7]));
}

// Static initializer of the colour basis table: zero, one, and the four unit
// vectors, at lbl_80239B58+0x20..0x80. The .ctors word stays in its auto unit.
extern "C" void fn_800AE8B8(void) {
    f32 one = lbl_801E7170;
    f32 zero = lbl_801E7174;
    lbl_80239B58[0x08] = zero;
    lbl_80239B58[0x09] = zero;
    lbl_80239B58[0x0A] = zero;
    lbl_80239B58[0x0B] = zero;
    lbl_80239B58[0x0C] = one;
    lbl_80239B58[0x0D] = one;
    lbl_80239B58[0x0E] = one;
    lbl_80239B58[0x0F] = one;
    lbl_80239B58[0x10] = one;
    lbl_80239B58[0x11] = zero;
    lbl_80239B58[0x12] = zero;
    lbl_80239B58[0x13] = zero;
    lbl_80239B58[0x14] = zero;
    lbl_80239B58[0x15] = one;
    lbl_80239B58[0x16] = zero;
    lbl_80239B58[0x17] = zero;
    lbl_80239B58[0x18] = zero;
    lbl_80239B58[0x19] = zero;
    lbl_80239B58[0x1A] = one;
    lbl_80239B58[0x1B] = zero;
    lbl_80239B58[0x1C] = zero;
    lbl_80239B58[0x1D] = zero;
    lbl_80239B58[0x1E] = zero;
    lbl_80239B58[0x1F] = one;
}
