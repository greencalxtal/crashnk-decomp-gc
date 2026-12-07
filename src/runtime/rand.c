// MSL C: pseudo-random generator (rand/srand).
// Source: doldecomp/mkdd libs/PowerPC_EABI_Support/src/Runtime/../MSL_C rand.c
// (CC0), Dolphin/rand.h dependency removed. Byte-identical to retail
// DOL .text:0x8007B5D0 (srand, 8 B) and .text:0x8007B5D8 (rand, 0x20 B),
// compiled with mwcc GC/2.7, docs/TOOLCHAIN.md runtime flags.

typedef unsigned int u32;

static u32 next = 1;

void srand(u32 seed) { next = seed; }

int rand(void) {
    next = next * 1103515245 + 12345;
    return ((next >> 16) & 0x7fff);
}
