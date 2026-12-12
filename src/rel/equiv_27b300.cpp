// REL unit .text 0x27B300..0x27B324 (Havok physics): three sub-object
// accessors. Each returns the address of a fixed member of the object held at
// +0x14 of the receiver: +0xF8, +0xEC, +0xC8.
// Read from build/GCNE7D/main_rel/asm/auto/tu_27b300.s.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): identical instructions,
// register choice only.

typedef unsigned char u8;
typedef unsigned int u32;

#define W(p, o) (*(u32*)((u8*)(p) + (o)))

extern "C" void* fn_1_27B300(void* self) {
    return (u8*)W(self, 0x14) + 0xF8;
}

extern "C" void* fn_1_27B30C(void* self) {
    return (u8*)W(self, 0x14) + 0xEC;
}

extern "C" void* fn_1_27B318(void* self) {
    return (u8*)W(self, 0x14) + 0xC8;
}
