// F2 seed (round 5): fn_800B3AE8, DOL .text:0x800B3AE8, size 0x98.
//
// python3 scripts/mwcc_sweep.py --source tools/seeds/fn_800B3AE8_hoist.c \
//     --section .text --offset 0xAE168 --size 0x98
//
// Retail shape (build/GCNE7D/asm/auto_03_800AE94C_text.s): leaf function,
// no mflr. Converts 4 bytes of the u32 at obj+0x43c to floats scaled by a
// constant and stores them to out[0..3] using the CW int->float idiom
// (high word 0x43300000 + byte in a stack double, lfd, fsub 2^52, fmuls by
// the f32 constant). Frame 0x30, conversions at r1+0x8/0x10/0x18/0x20.
//
// VERSION-DIAGNOSTIC PROLOGUE: retail starts
//     lwz r8, 0x43c(r3)          <- param load
//     lis r3, lbl_801E7220@ha    <- r3 (dead obj) reused for const addr
//     stwu r1, -0x30(r1)
// i.e. BOTH the param load and the constant address are hoisted ABOVE the
// frame setup. In the round-2 synthetic (tools/seeds/discriminate.c,
// struct_copy) 2.0 keeps stwu first while 2.0p1/2.5/2.6/2.7 hoist param
// loads above it, so the position of `lwz r8` vs `stwu` splits 2.0 from the
// rest if this C is faithful. (It is the only function in the DOL whose
// prologue hoists a param load above stwu.)
//
// Byte extraction order b0..b3 (top..low): srwi 24 (no mask), extrwi 8,8,
// extrwi 8,16, clrlwi 24. Multiply written K * byte so the fmuls operand
// order is (f5=K, f1=byte) as in retail.

typedef unsigned int u32;
typedef unsigned char u8;
typedef double f64;
typedef float f32;

// obj+0x43c holds the packed colour; the member access (vs pointer
// arithmetic) is what puts the loaded u32 in r8 and the constant address in
// r9, matching retail's register allocation.
typedef struct ColSrc {
    u8 pad[0x43c];
    u32 color;
} ColSrc;

extern const f64 lbl_801E7220;  // 2^52 double for the int->float dance
extern const f32 lbl_801E7218;  // per-byte scale constant

void fn_800B3AE8(const ColSrc* obj, f32* out) {
    out[0] = lbl_801E7218 * (f32)(u8)(obj->color >> 24);
    out[1] = lbl_801E7218 * (f32)(u8)(obj->color >> 16);
    out[2] = lbl_801E7218 * (f32)(u8)(obj->color >> 8);
    out[3] = lbl_801E7218 * (f32)(u8)obj->color;
}
