// ig unit .text 0x800CC054-0x800CC0EC
// Engine unit (1 function): mode-gated pass over the buffer at +0x34, then the
// optional callback at +0x44.
#include "ig/ig_types.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))

extern "C" {
igS32 fn_800B995C(void* clut);
igU8 fn_800CBB7C(igS32 mode);
igU8 fn_800CBE6C(igS32 mode);
void fn_800CBFF4(igU8* buf, igS32 count, igS32 mode);
}

extern "C" igS32 fn_800CC054(void* self) {
    igS32 mode = FLD(igS32, self, 0x2C);
    if (!fn_800CBE6C(mode) && !fn_800CBB7C(mode))
        return 1;
    if (FLD(void*, self, 0x34) != 0)
        fn_800CBFF4(FLD(igU8*, self, 0x34), FLD(igS32, self, 0x8) * FLD(igS32, self, 0xC), mode);
    if (fn_800CBB7C(mode) && FLD(void*, self, 0x44) != 0)
        return fn_800B995C(FLD(void*, self, 0x44));
    return 1;
}
