// Engine unit .text 0x800AF860..0x800AFA30: two skinning loops (weighted
// accumulation and direct transform) and the initializer that publishes them.
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"
#include "ig/ig_twins.h"

typedef igF32 f32;
typedef igU8 u8;
typedef igU32 u32;

struct Vec4 {
    f32 x, y, z, w;
};

struct Vec3 {
    f32 x, y, z;
};

struct M44 {
    f32 m[16];
};

extern "C" {
extern f32 lbl_801E7188;
extern f32 lbl_801E718C;
extern void* lbl_80239BF8;
extern void* lbl_80239BFC;
}

extern "C" void fn_800AF860(Vec4* pos, u32 count, f32* weights, u8* indices,
                            u32 n, M44* mats, Vec3* out, u32 outStride) {
    f32 threshold = lbl_801E718C;
    f32 zero = lbl_801E7188;
    for (u32 i = 0; i < count; i++) {
        out->x = zero;
        out->y = zero;
        out->z = zero;
        for (u32 j = 0; j < n; j++) {
            f32 w = *weights++;
            u8 b = *indices++;
            if (w > threshold) {
                M44* m = (M44*)((char*)mats + (b << 6));
                f32 x = m->m[0x30 / 4] + pos->x * m->m[0x00 / 4] +
                        pos->y * m->m[0x10 / 4] + pos->z * m->m[0x20 / 4];
                f32 y = m->m[0x34 / 4] + pos->x * m->m[0x04 / 4] +
                        pos->y * m->m[0x14 / 4] + pos->z * m->m[0x24 / 4];
                f32 z = m->m[0x38 / 4] + pos->x * m->m[0x08 / 4] +
                        pos->y * m->m[0x18 / 4] + pos->z * m->m[0x28 / 4];
                out->x += x * w;
                out->y += y * w;
                out->z += z * w;
            }
        }
        pos++;
        out = (Vec3*)((char*)out + outStride);
    }
}

extern "C" void fn_800AF968(Vec4* pos, u32 count, void* unused, u8* indices,
                            u32 indexStride, M44* mats, Vec3* out, u32 outStride) {
    for (u32 i = 0; i < count; i++) {
        u8 b = *indices;
        indices += indexStride;
        M44* m = (M44*)((char*)mats + (b << 6));
        out->x = m->m[0x30 / 4] + pos->x * m->m[0x00 / 4] +
                 pos->y * m->m[0x10 / 4] + pos->z * m->m[0x20 / 4];
        out->y = m->m[0x34 / 4] + pos->x * m->m[0x04 / 4] +
                 pos->y * m->m[0x14 / 4] + pos->z * m->m[0x24 / 4];
        out->z = m->m[0x38 / 4] + pos->x * m->m[0x08 / 4] +
                 pos->y * m->m[0x18 / 4] + pos->z * m->m[0x28 / 4];
        pos++;
        out = (Vec3*)((char*)out + outStride);
    }
}

extern "C" void fn_800AFA0C() {
    lbl_80239BF8 = (void*)fn_800AF860;
    lbl_80239BFC = (void*)fn_800AF968;
}

#ifndef PORT
// 0x800AFA30: instance creation and immediate delete.
extern "C" char lbl_802081DC[];

IG_CREATE1(fn_800AFA30, 0x8, lbl_802081DC)
#endif
