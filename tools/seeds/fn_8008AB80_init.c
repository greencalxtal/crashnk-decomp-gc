// F2 seed (round 4): fn_8008AB80, DOL .text:0x8008AB80, size 0x40.
// Small "fill arg struct + call" helper reconstructed from retail asm:
//
//   python3 scripts/mwcc_sweep.py --source tools/seeds/fn_8008AB80_init.c \
//       --section .text --offset 0x85200 --size 0x40
//
// Retail shape: stwu/mflr prologue interleaved with 4 lfs/stfs member
// copies from src (r4) into dst->0xC..0x18 (r3), then bl fn_8008AB38.
// The prologue/first-load scheduling differs between mwcc codegen groups
// (2.5/2.6/2.7 hoist loads above stwu on struct-copy-like code).

typedef unsigned char u8;

struct Dst {
    u8 pad[0xC];
    float f12, f16, f20, f24;
};

struct Src {
    float f0, f4, f8, f12;
};

extern void fn_8008AB38(struct Dst* dst);

void fn_8008AB80(struct Dst* dst, const struct Src* src) {
    dst->f12 = src->f0;
    dst->f16 = src->f4;
    dst->f20 = src->f8;
    dst->f24 = src->f12;
    fn_8008AB38(dst);
}
