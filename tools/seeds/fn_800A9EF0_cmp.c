// F2 seed (round 5): fn_800A9EF0, DOL .text:0x800A9EF0, size 0x6C.
//
// python3 scripts/mwcc_sweep.py --source tools/seeds/fn_800A9EF0_cmp.c \
//     --section .text --offset 0xA4570 --size 0x6C
//
// Retail shape (build/GCNE7D/asm/auto_03_800A9014_text.s): validity check
// for a path/volume object pair.
//   stwu r1,-0x20; mflr r0;
//   lfs f1, 0x8(r4); lfs f0, 0x14(r4);   <- member loads SCHEDULED ABOVE
//   stw r0, 0x24(r1);                       the LR save
//   fcmpo f1, f0; stw r31, 0x1c(r1); mr r31, r3;
//   ble body; else li r3,0; b end;
//   body: lwz r0, 0x18(r31); mr r3, r4; addi r5, r1, 0x8; nor r0; clrlwi r4,29;
//         bl fn_800A15E8; mr r3, r31; addi r4, r1, 0x8; bl fn_800AA5C8;
//         subfic r0, r3, 2; cntlzw r0; srwi r3, r0, 5;  (ret == 2)
//   end: epilogue.
//
// The member loads landing between `mflr` and the LR save is the
// version-diagnostic part: on the same shape (pointer-arg member loads as
// the first DAG ops, non-leaf) mwcc 2.0 emits the LR save BEFORE any load,
// while 2.5/2.6/2.7 hoist the loads above it (probe: build/f2/corpus2.c
// copy_nl / scale_nl1).

typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct T {
    u8 p0[8];
    f32 f8;
    u8 p1[8];
    f32 f14;
    u32 f18;
} T;

typedef struct L {
    u32 w[4];
} L;

extern int fn_800A15E8(T*, u32, L*);
extern int fn_800AA5C8(T*, L*);

int fn_800A9EF0(T* a, T* b) {
    L l;
    if (b->f8 > b->f14)
        return 0;
    fn_800A15E8(b, ~a->f18 & 7, &l);
    return fn_800AA5C8(a, &l) == 2;
}
