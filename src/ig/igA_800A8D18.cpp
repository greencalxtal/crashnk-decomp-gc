// Engine unit .text 0x800A8D18..0x800A8FA0: vector transforms by a 4x4 matrix
// (3x3 rotation, point with w divide) and frustum-plane extraction from a
// projection matrix (3 functions). Reconstructed from the retail
// disassembly; every call's arguments were traced in the asm.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

typedef igF32 f32;
typedef igS32 s32;
typedef igU32 u32;

struct M44 {
    f32 m[16];
};

struct V3 {
    f32 x, y, z;
};

extern "C" {
extern f32 lbl_801E7008;   // 1.0f
extern f32 lbl_801E700C;   // 0.0f
extern f32 lbl_801E7010;   // w epsilon
extern f32 lbl_801E702C;   // 2.0f
extern f32 lbl_801E7034;   // 0.5f
}

// Rotates count 3-vectors by the 3x3 part of m.
extern "C" void fn_800A8D18(M44* m, V3* in, V3* out, u32 count) {
    for (u32 i = 0; i < count; i++) {
        f32 x = in[i].x, y = in[i].y, z = in[i].z;
        out[i].x = x * m->m[0] + y * m->m[4] + z * m->m[8];
        out[i].y = x * m->m[1] + y * m->m[5] + z * m->m[9];
        out[i].z = x * m->m[2] + y * m->m[6] + z * m->m[10];
    }
}

// Transforms count points by the full matrix, dividing by w when it is not 1.
extern "C" void fn_800A8D9C(M44* m, V3* in, V3* out, u32 count) {
    for (u32 i = 0; i < count; i++) {
        f32 x = in[i].x, y = in[i].y, z = in[i].z;
        out[i].x = x * m->m[0] + y * m->m[4] + z * m->m[8] + m->m[12];
        out[i].y = x * m->m[1] + y * m->m[5] + z * m->m[9] + m->m[13];
        out[i].z = x * m->m[2] + y * m->m[6] + z * m->m[10] + m->m[14];
        f32 w = x * m->m[3] + y * m->m[7] + z * m->m[11] + m->m[15];
        if (w != lbl_801E7008) {
            f32 aw = w < 0.0f ? -w : w;
            if (aw < lbl_801E7010) w = lbl_801E7010;
            f32 inv = lbl_801E7008 / w;
            out[i].x *= inv;
            out[i].y *= inv;
            out[i].z *= inv;
        }
    }
}

// Extracts left/right, bottom/top and near/far planes from a projection
// matrix (writes two floats per plane pair).
extern "C" void fn_800A8ED0(M44* m, f32* left, f32* right, f32* bottom, f32* top,
                            f32* nearOut, f32* farOut) {
    f32 one = lbl_801E7008;
    f32 r = m->m[10];
    f32 nearZ = m->m[14] * lbl_801E7034;
    f32 a = one - r;
    if (a == lbl_801E700C) return;
    f32 b = one + r;
    if (b == lbl_801E700C) return;
    if (m->m[0] == lbl_801E700C) return;
    f32 invA = b / a;
    f32 invB = a / b;
    f32 t1 = nearZ * (one + invB);
    f32 t2 = -nearZ * (one + invA);
    *nearOut = t2;
    *farOut = t1;
    f32 scale = *nearOut / m->m[0];
    f32 twice = lbl_801E702C * scale;
    f32 l = -(scale * (one - m->m[8]));
    *left = l;
    *right = twice + l;
    f32 bt = -(scale * (one - m->m[9]));
    *bottom = bt;
    *top = twice + bt;
}
