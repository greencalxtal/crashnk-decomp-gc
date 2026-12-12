// REL unit .text 0x27B1F8..0x27B204 (Havok physics): accessor. Returns the
// float at +0x14 of the sub-object held at +0x14 of the receiver.
// Read from build/GCNE7D/main_rel/asm/auto/tu_27b1f8.s.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): identical 4 instructions,
// register choice only.

typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

#define W(p, o) (*(u32*)((u8*)(p) + (o)))
#define F(p, o) (*(f32*)((u8*)(p) + (o)))

extern "C" f32 fn_1_27B1F8(void* self) {
    return F((void*)W(self, 0x14), 0x14);
}
