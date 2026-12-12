// REL unit .text 0x242688..0x242694 (Havok physics): sets a state word.
// Read from build/GCNE7D/main_rel/asm/auto/tu_242688.s.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).

typedef unsigned char u8;
typedef unsigned int u32;

#define W(p, o) (*(u32*)((u8*)(p) + (o)))

extern "C" void fn_1_242688(void* self) {
    W(self, 0xF4) = 3;
}
