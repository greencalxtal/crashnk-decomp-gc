// REL unit .text 0x257038..0x257054 (Havok physics): initialises a Havok
// helper: stores the argument at +0x30, clears +0x6C, sets the byte at +0 to
// 1 and clears the byte at +0x58.
// Read from build/GCNE7D/main_rel/asm/auto/tu_257038.s.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).

typedef unsigned char u8;
typedef unsigned int u32;

#define B(p, o) (*(u8*)((u8*)(p) + (o)))
#define W(p, o) (*(u32*)((u8*)(p) + (o)))

extern "C" void fn_1_257038(void* self, u32 a) {
    W(self, 0x30) = a;
    W(self, 0x6C) = 0;
    B(self, 0) = 1;
    B(self, 0x58) = 0;
}
