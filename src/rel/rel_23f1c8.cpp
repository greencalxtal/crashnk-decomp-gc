// REL unit .text 0x23F1C8..0x23F1D4 (Havok physics): stores two words of a
// Havok object at +0x18B8/+0x18BC.
// Read from build/GCNE7D/main_rel/asm/auto/tu_23f1c8.s.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).

typedef unsigned char u8;
typedef unsigned int u32;

#define W(p, o) (*(u32*)((u8*)(p) + (o)))

extern "C" void fn_1_23F1C8(void* self, u32 a, u32 b) {
    W(self, 0x18B8) = a;
    W(self, 0x18BC) = b;
}
