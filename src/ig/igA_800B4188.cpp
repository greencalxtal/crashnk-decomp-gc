// Engine unit .text 0x800B4188..0x800B461C: the paired-single skinning
// family. Retail does the matrix-list accumulation with paired singles; this
// is plain scalar C with the same results and the same written elements.
// Reconstructed from the retail disassembly. Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

typedef igF32 f32;
typedef igS32 s32;
typedef igU8 u8;
typedef igU32 u32;

struct V3 {
    f32 x, y, z;
};

extern "C" {
void GXSetVtxAttrFmt(s32 a, s32 b, s32 c, s32 d, s32 e);
s32 fn_800E5BC4();
}

// out[i] = sum_j w[j] * (M[idx[j]] * pos[i]) for the first n weights that are
// not zero. The matrix is a 4x4 affine transform; only x, y, z are stored.
extern "C" void fn_800B4188(V3* pos, s32 count, f32* mats, f32* weights,
                            u8* indices, s32 n, V3* out) {
    for (s32 i = 0; i < count; i++) {
        f32 px = pos[i].x;
        f32 py = pos[i].y;
        f32 pz = pos[i].z;
        f32 ax = 0.0f, ay = 0.0f, az = 0.0f;
        for (s32 j = 0; j < n; j++) {
            u8 idx = indices[i * n + j];
            f32 w = weights[i * n + j];
            if (w == 0.0f)
                break;
            f32* m = mats + idx * 16;
            f32 x = m[0] * px + m[4] * py + m[8] * pz + m[12];
            f32 y = m[1] * px + m[5] * py + m[9] * pz + m[13];
            f32 z = m[2] * px + m[6] * py + m[10] * pz + m[14];
            ax += x * w;
            ay += y * w;
            az += z * w;
        }
        out[i].x = ax;
        out[i].y = ay;
        out[i].z = az;
    }
}

// out[i] = M[indices[i * stride]] * src[i] (full 4x4, xyz stored).
extern "C" void fn_800B4284(V3* src, s32 count, f32* mats, u8* indices,
                            s32 stride, V3* out) {
    for (s32 i = 0; i < count; i++) {
        V3 v = src[i];
        u8 idx = indices[i * stride];
        f32* m = mats + idx * 16;
        out[i].x = m[0] * v.x + m[4] * v.y + m[8] * v.z + m[12];
        out[i].y = m[1] * v.x + m[5] * v.y + m[9] * v.z + m[13];
        out[i].z = m[2] * v.x + m[6] * v.y + m[10] * v.z + m[14];
    }
}

// out = M[*indices] * src (3x4, no translation add). `weights` and `stride`
// are passed through by the callers but not read here.
extern "C" void fn_800B4310(V3* src, f32* mats, f32* weights, u8* indices,
                            s32 stride, V3* out) {
    u8 idx = *indices;
    f32* m = mats + idx * 16;
    f32 s0 = src->x;
    f32 s1 = src->y;
    f32 s2 = src->z;
    f32 x = m[0] * s0 + m[4] * s1 + m[8] * s2;
    f32 y = m[1] * s0 + m[5] * s1 + m[9] * s2;
    f32 z = m[2] * s0 + m[6] * s1 + m[10] * s2;
    out->x = x;
    out->y = y;
    out->z = z;
}

// Per-element wrapper around fn_800B4310.
extern "C" void fn_800B4368(V3* pos, s32 count, f32* mats, f32* weights,
                            u8* indices, s32 stride, V3* out) {
    for (s32 i = 0; i < count; i++)
        fn_800B4310(pos + i, mats, weights + i * stride, indices + i * stride,
                    stride, out + i);
}

// Three elements per index, one index per element triplet.
extern "C" void fn_800B43F4(V3* src, s32 count, f32* mats, f32* weights,
                            u8* indices, s32 stride, V3* out) {
    for (s32 i = 0; i < count; i++)
        for (s32 k = 0; k < 3; k++)
            fn_800B4310(src + i * 3 + k, mats, weights + i * stride,
                        indices + i * stride, stride, out + i * 3 + k);
}

// Attribute stream setup: one call per attribute kind present in `flags`.
extern "C" void fn_800B44E0(void* unused, s32 stream, u32 flags) {
    if (flags & 1)
        GXSetVtxAttrFmt(stream, 9, 1, 4, 0);
    if (flags & 2) {
        if (flags & 0x80)
            GXSetVtxAttrFmt(stream, 0x19, 1, 4, 0);
        else
            GXSetVtxAttrFmt(stream, 0xA, 0, 4, 0);
    }
    if (flags & 4)
        GXSetVtxAttrFmt(stream, 0xB, 1, 5, 0);
    for (u32 i = 0; i < ((flags >> 3) & 7); i++)
        GXSetVtxAttrFmt(stream, i + 0xD, 1, 4, 0);
}

// Latch the pending value into the slot the object published.
extern "C" void fn_800B45CC(void* self) {
    if (*(u8*)((char*)self + 0x46C)) {
        s32 v = fn_800E5BC4();
        s32* slot = *(s32**)((char*)self + 0x470);
        if (slot)
            *slot = v;
        *(u8*)((char*)self + 0x46C) = 0;
    }
}
