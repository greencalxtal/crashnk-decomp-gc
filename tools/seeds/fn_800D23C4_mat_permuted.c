// F2 seed (round 6, permuter): fn_800D23C4, DOL .text:0x800D23C4, size 0xA0.
//
// Warm-started decomp-permuter result. This is a *partial* tie, kept because
// it is by far the best reconstruction so far: 16/40 words vs 3/40 for the
// manual seed in `fn_800D23C4_mat.c`, with the correct function size (0xA0).
// It ties across 1.3-2.7, so it is not a version discriminator either.
//
//   python3 scripts/mwcc_sweep.py --source tools/seeds/fn_800D23C4_mat_permuted.c \
//       --section .text --offset 0xCCA44 --size 0xA0 \
//       --flags "<base flags> -fp_contract off"
//
// How it was produced (decomp-permuter, mwcc GC/2.7 via wibo, ~7 ms/compile):
//   round 1: seeded from tools/seeds/fn_800D23C4_mat.c        ->  8/40
//   round 2: warm-started from that candidate                 -> 14/40
//   round 3: warm-started from the 14/40 candidate             -> 16/40 (this file)
//
// The raw permuter candidates read an uninitialized local (`new_var`), i.e.
// undefined behaviour; this file is the same shape with the pointer
// initialised at its declaration, and it reproduces the same 16/40.
//
// Shape changes vs the manual seed, in the order they were found useful:
//   - `m[6]` and `m[7]` are hoisted into float temps before the `t` block;
//   - `m[8] * f2` is hoisted into a temp between the `t.y` and `t.z` stores;
//   - the three `o1` stores are emitted z, x, y;
//   - `m` is read through a local `float*` (`new_var`);
//   - the second `o2` element is computed into a temp first.
//
// Remaining gap (24 words): retail multiplies in place into the freshly
// loaded register (`lfs f0, 0xc(r3); fmuls f0, f0, f1`) and keeps the first
// partial sum in f9 across the o2 block.  That is register *allocation* -
// mwcc schedules before coloring, so it is the coloring pass's decision, not
// the scheduler's - hence source shape only influences it indirectly.  More
// permuter rounds seeded from this file are the cheap way to keep poking.
// The 2.5-vs-2.6 bitfield layout difference (tools/seeds/mwcc_bitfield_layout.c)
// is unrelated to this function.
//
// Retail m-offsets, for reference: block 1 at r3+0x00/0x04/0x08 (bases),
// +0xc/0x10/0x14 (*f1), +0x18/0x1c/0x20 (*f2); block 2 at +0x54/0x58
// (bases), +0x5c/0x60 (*f1). out1 = 3 floats via r4, out2 = 2 floats via r6,
// r5 unused (unused 4th GPR arg `X`), f1/f2 are the two scalar arguments.

typedef unsigned char u8;

struct Vec3 { float x, y, z; };
struct Vec2 { float x, y; };

void fn_800D23C4(float* m, float f1, float f2, struct Vec3* o1, void* X, struct Vec2* o2) {
    float new_var3;
    float new_var2;
    float new_var5;
    struct Vec3 t;
    struct Vec3* tp = &t;
    float new_var4;
    float* new_var = m;

    new_var2 = m[6];
    tp->x = m[0] + (m[3] * f1);
    new_var4 = m[7];
    tp->y = (m[4] * f1) + m[1];
    new_var5 = new_var[8] * f2;
    tp->z = m[2] + (m[5] * f1);
    o1->z = tp->z + new_var5;
    o1->x = tp->x + (new_var2 * f2);
    o1->y = tp->y + (new_var4 * f2);
    new_var3 = new_var[22] + (new_var[24] * f1);
    o2->x = new_var[21] + (new_var[23] * f1);
    o2->y = new_var3;
}
