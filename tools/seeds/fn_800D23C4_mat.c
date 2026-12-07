// F2 seed (round 4/5): fn_800D23C4, DOL .text:0x800D23C4, size 0xA0.
// Matrix-transform probe. Retail keeps partial sums in dead stack homes
// at 8/12/16(r1) (never reloaded) and emits fmuls+fadds instead of fmadds:
// both reproduce with an address-taken local struct + -fp_contract off:
//
//   python3 scripts/mwcc_sweep.py --source tools/seeds/fn_800D23C4_mat.c \
//       --section .text --offset 0xCCA44 --size 0xA0 \
//       --flags "<base flags> -fp_contract off"
//
// Round-5 signature fix: retail stores o2 through r6, so there is an
// unused 4th GPR arg (r5) between o1 and o2 - added as `void* X`.
// Size now matches (0xa0) but the body still ties at 3/40 across
// 1.3-2.7: the FP register allocation and load interleaving differ
// (retail multiplies in place into the load register, e.g.
// `lfs f0, 0xc(r3); fmuls f0, f0, f1`, keeps partial1 in f9 and defers
// the t.z dead store until after the o2 block; no source variant tried -
// plain local, tp pointer, mul-first operand order, const m, by-value
// helper call/return - reproduces that allocation). Retail m-offsets:
// block 1 at r3+0x00/0x04/0x08 (bases), +0xc/0x10/0x14 (*f1),
// +0x18/0x1c/0x20 (*f2); block 2 at +0x54/0x58 (bases), +0x5c/0x60 (*f1).
//
// out1 = (m0..m2 + m3..m5*f1) + m6..m8*f2 (3 floats via r4),
// out2 = m21..m22 + m23..m24*f1 (2 floats via r6).

typedef unsigned char u8;

struct Vec3 { float x, y, z; };
struct Vec2 { float x, y; };

void fn_800D23C4(float* m, float f1, float f2, struct Vec3* o1, void* X, struct Vec2* o2) {
    struct Vec3 t;
    struct Vec3* tp = &t;
    tp->x = m[0] + m[3] * f1;
    tp->y = m[1] + m[4] * f1;
    tp->z = m[2] + m[5] * f1;
    o1->x = tp->x + m[6] * f2;
    o1->y = tp->y + m[7] * f2;
    o1->z = tp->z + m[8] * f2;
    o2->x = m[21] + m[23] * f1;
    o2->y = m[22] + m[24] * f1;
}
