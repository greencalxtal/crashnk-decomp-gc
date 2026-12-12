// REL unit .text 0x293394..0x2933EC (Havok physics): per-frame update of a
// Havok contact/constraint list. The object holds a count at +0x28C and an
// array of pointers at +0x290; every element goes to fn_1_28F20C.
// Read from build/GCNE7D/main_rel/asm/auto/tu_293394.s.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same loop, offsets and call;
// register choices only.

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

#define W(p, o) (*(u32*)((u8*)(p) + (o)))

extern "C" void fn_1_28F20C(void* a);

extern "C" void fn_1_293394(void* self) {
    u32* p = (u32*)W(self, 0x290);
    u32* end = (u32*)((u8*)p + 4 * W(self, 0x28C));
    while (p != end) {
        fn_1_28F20C((void*)*p);
        p++;
    }
}
