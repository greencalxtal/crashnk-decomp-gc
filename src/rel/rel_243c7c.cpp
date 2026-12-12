// REL unit .text 0x243C7C..0x243C90 (Havok physics): three-level accessor.
// Read from build/GCNE7D/main_rel/asm/auto/tu_243c7c.s.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).

typedef unsigned char u8;
typedef unsigned int u32;

#define W(p, o) (*(u32*)((u8*)(p) + (o)))

extern "C" u32 fn_1_243C7C(void* self) {
    return W((void*)W((void*)W(self, 0xF0), 0x124), 0x84);
}
