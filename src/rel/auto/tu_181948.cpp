// REL unit .text 0x181948-0x18197C (Level data and scene object classes).
// Returns the object at +0x20, or runs fn_800EDCB8 on it when the flag byte at +0x40 is set.
//
// EQUIVALENT (retail: build/GCNE7D/main_rel/asm/auto/tu_181948.s).

typedef unsigned char u8;

#define P(p, o) (*(void**)((u8*)(p) + (o)))
#define B(p, o) (*(u8*)((u8*)(p) + (o)))

extern "C" {
void* fn_800EDCB8(void* self);

void* fn_1_181948(void* self) {
    if (B(self, 0x40) != 0) return fn_800EDCB8(self);
    return P(self, 0x20);
}
}
