// REL unit .text 0x249F9C..0x249FC4 (Havok physics): ring index. Adds i to
// the cursor at +8, subtracts the size at +0 once when it passed the end, and
// returns the element at +0xC with a 4-byte stride.
// Read from build/GCNE7D/main_rel/asm/auto/tu_249f9c.s.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).

typedef unsigned char u8;
typedef unsigned int u32;

#define W(p, o) (*(u32*)((u8*)(p) + (o)))

extern "C" u32* fn_1_249F9C(void* self, u32 i) {
    u32 off = i + W(self, 8);
    if (off >= W(self, 0))
        off -= W(self, 0);
    return (u32*)(W(self, 0xC) + 4 * off);
}
