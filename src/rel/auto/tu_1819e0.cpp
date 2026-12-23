// REL unit .text 0x1819E0-0x1819F4 (Level data and scene object classes).
// Returns (+0xC != 0) as a 0/1 value (see fn_1_18198C).
//
// EQUIVALENT (retail: build/GCNE7D/main_rel/asm/auto/tu_1819e0.s).

typedef unsigned char u8;
typedef unsigned int u32;

#define P(p, o) (*(void**)((u8*)(p) + (o)))

extern "C" {
u32 fn_1_1819E0(void* self) {
    return P(self, 0x0C) != 0;
}
}
