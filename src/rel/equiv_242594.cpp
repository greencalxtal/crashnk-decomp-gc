// REL unit .text 0x242594..0x2425B4 (Havok physics): initialises a small
// inline container at +0. The byte argument is stored at +8 and then
// overwritten by the self-referential pointer self+4 (retail keeps both
// stores).
// Read from build/GCNE7D/main_rel/asm/auto/tu_242594.s.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).

typedef unsigned char u8;
typedef unsigned int u32;

#define B(p, o) (*(u8*)((u8*)(p) + (o)))
#define W(p, o) (*(u32*)((u8*)(p) + (o)))

extern "C" void fn_1_242594(void* self, u8* src) {
    u8 v = *src;
    W(self, 0) = 0;
    W(self, 4) = 0;
    B(self, 8) = v;
    W(self, 8) = (u32)((u8*)self + 4);
}
