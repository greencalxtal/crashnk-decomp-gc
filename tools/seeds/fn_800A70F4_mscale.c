// F2 seed (round 5): fn_800A70F4, DOL .text:0x800A70F4, size 0xA0.
//
// python3 scripts/mwcc_sweep.py --source tools/seeds/fn_800A70F4_mscale.c \
//     --section .text --offset 0xA1774 --size 0xA0
//
// Retail shape (build/GCNE7D/asm/auto_03_8009BAD0_text.s): in-place scale of
// a 4x3 matrix (12 consecutive floats at r3) by the components of a Vec3
// passed BY VALUE (hidden pointer r4): elements 0..3 *= s.x, 4..7 *= s.y,
// 8..11 *= s.z. Fully serialized per element: lfs m[i]; fmuls; stfs m[i].
//
// VERSION DIAGNOSTIC (probe build/f2/corpus5.c): on this exact shape
//   - 2.0 re-loads the scale component (lfs 0(r4)) for EVERY element and
//     uses a fresh register pair per element (size 0xc4);
//   - 2.5/2.6/2.7 load all three scale components up front into f3/f2/f1
//     and reuse them (size 0xa0, exactly the retail order).

typedef float f32;

typedef struct V3 {
    f32 x, y, z;
} V3;

void fn_800A70F4(float* m, V3 s) {
    m[0] *= s.x; m[1] *= s.x; m[2] *= s.x; m[3] *= s.x;
    m[4] *= s.y; m[5] *= s.y; m[6] *= s.y; m[7] *= s.y;
    m[8] *= s.z; m[9] *= s.z; m[10] *= s.z; m[11] *= s.z;
}
