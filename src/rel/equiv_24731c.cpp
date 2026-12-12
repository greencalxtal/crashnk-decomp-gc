// REL unit .text 0x24731C..0x24736C (Havok physics): lazy init. When +0xEC is
// clear and arg is non-null it calls fn_1_2481AC(self->0x154, arg) and sets
// +0xEC; returns self->0x150.
// Read from build/GCNE7D/main_rel/asm/auto/tu_24731c.s.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).

typedef unsigned char u8;
typedef unsigned int u32;

#define B(p, o) (*(u8*)((u8*)(p) + (o)))
#define W(p, o) (*(u32*)((u8*)(p) + (o)))

extern "C" void* fn_1_2481AC(void* self, void* arg);

extern "C" void* fn_1_24731C(void* self, void* arg) {
    if (B(self, 0xEC) == 0 && arg != 0) {
        fn_1_2481AC((void*)W(self, 0x154), arg);
        B(self, 0xEC) = 1;
    }
    return (void*)W(self, 0x150);
}
