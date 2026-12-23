// REL unit .text 0x1819A8-0x1819B8 (Level data and scene object classes).
// Element address: base at +0x34 plus index * 0x40.
//
// EQUIVALENT (retail: build/GCNE7D/main_rel/asm/auto/tu_1819a8.s).

typedef unsigned char u8;
typedef signed int s32;

#define P(p, o) (*(void**)((u8*)(p) + (o)))

extern "C" {
void* fn_1_1819A8(void* self, s32 i) {
    return (u8*)P(self, 0x34) + (i << 6);
}
}
