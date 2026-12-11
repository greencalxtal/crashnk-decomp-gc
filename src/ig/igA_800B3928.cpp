// Engine unit .text 0x800B3928..0x800B39C8: stores two pointers and bumps the
// change counter, and registers five jump-table entries through fn_8002CE2C
// (2 functions). Reconstructed from the retail disassembly; every call's
// arguments were traced in the asm. Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

typedef igS32 s32;
typedef igU32 u32;

extern "C" {
extern u32 jumptable_80208568[];
extern void fn_8002CE2C(void* self, s32 index, void* ptr);
}

extern "C" void fn_800B3928(void* self, void* a, void* b) {
    *(void**)((char*)self + 0x44) = a;
    *(void**)((char*)self + 0x50) = b;
    (*(s32*)((char*)self + 0x48))++;
}

// r3 is unused: the object to register the handlers on comes in r4.
extern "C" void fn_800B3940(void* unused, void* self) {
    fn_8002CE2C(self, 1, &jumptable_80208568[0x28 / 4]);
    fn_8002CE2C(self, 2, &jumptable_80208568[0x34 / 4]);
    fn_8002CE2C(self, 3, &jumptable_80208568[0x38 / 4]);
    fn_8002CE2C(self, 4, &jumptable_80208568[0x28 / 4]);
    fn_8002CE2C(self, 5, &jumptable_80208568[0x34 / 4]);
}
