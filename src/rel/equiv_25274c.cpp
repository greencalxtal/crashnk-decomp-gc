// REL unit .text 0x25274C..0x252764 (Havok physics): compares the handle
// words at +4 and returns 1 when they differ.
// Read from build/GCNE7D/main_rel/asm/auto/tu_25274c.s.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).

typedef unsigned char u8;
typedef unsigned int u32;

#define W(p, o) (*(u32*)((u8*)(p) + (o)))

extern "C" u32 fn_1_25274C(void* self, void* other) {
    return W(self, 4) != W(other, 4);
}
