// REL unit .text 0x18198C-0x1819A0 (Level data and scene object classes).
// Returns (+0x20 != 0) as a 0/1 byte: the retail subic/subfe pair yields the carry, i.e. the non-zero test.
//
// EQUIVALENT (retail: build/GCNE7D/main_rel/asm/auto/tu_18198c.s).

typedef unsigned char u8;
typedef unsigned int u32;

#define P(p, o) (*(void**)((u8*)(p) + (o)))

extern "C" {
u32 fn_1_18198C(void* self) {
    return P(self, 0x20) != 0;
}
}
