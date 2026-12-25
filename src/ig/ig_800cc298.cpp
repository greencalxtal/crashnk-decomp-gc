// ig unit .text 0x800CC298-0x800CC330
// Engine unit (1 function): same shape as fn_800CC054, with fn_800CBFAC as the
// mode-gated pass and fn_800B9B64 as the optional callback.
#include "ig/ig_types.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))

extern "C" {
igS32 fn_800B9B64(void* clut);
igU8 fn_800CBB7C(igS32 mode);
igU8 fn_800CBE6C(igS32 mode);
void fn_800CBFAC(igU8* rec, igS32 count, igS32 mode);
}

extern "C" igS32 fn_800CC298(void* self) {
    igS32 mode = FLD(igS32, self, 0x2C);
    if (!fn_800CBE6C(mode) && !fn_800CBB7C(mode))
        return 1;
    if (FLD(void*, self, 0x34) != 0)
        fn_800CBFAC(FLD(igU8*, self, 0x34), FLD(igS32, self, 0x8) * FLD(igS32, self, 0xC), mode);
    if (fn_800CBB7C(mode) && FLD(void*, self, 0x44) != 0)
        return fn_800B9B64(FLD(void*, self, 0x44));
    return 1;
}
