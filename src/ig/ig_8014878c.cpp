// Engine unit .text 0x8014878C..0x80148854: field getters with static defaults.
#include "ig/ig_twins.h"

#pragma auto_inline off

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VFN(obj, off) ((*(void***)(obj))[(off) / 4])

extern "C" char lbl_80239B10[];
extern "C" igS8 lbl_802426E8; // guard of the static below
extern "C" igF32 lbl_802426EC[3];
extern "C" igF32 __float_max;

extern "C" void* fn_8014878C(void* self) {
#ifdef PORT
    if (!self) return lbl_80239B10;
#endif
    return (igU8*)FLD(void*, self, 0x10) + 0x10;
}

extern "C" void* fn_80148798(void* self) {
#ifdef PORT
    if (!self) return lbl_80239B10;
#endif
    igU8* p = FLD(igU8*, self, 0x14);
    if (p)
        return p + 0x10;
    return lbl_80239B10;
}

extern "C" void* fn_801487B8(void* self) {
    if (!lbl_802426E8) {
        lbl_802426E8 = 1;
        lbl_802426EC[0] = __float_max;
        lbl_802426EC[1] = __float_max;
        lbl_802426EC[2] = __float_max;
    }
#ifdef PORT
    if (!self) return lbl_802426EC;
#endif
    igU8* p = FLD(igU8*, self, 0x14);
    if (p)
        return p + 0x1C;
    return lbl_802426EC;
}

extern "C" void* fn_8014880C(void* self) {
#ifdef PORT
    if (!self) return 0;
#endif
    void* v = FLD(void*, self, 0x8);
    if (v)
        return v;
    void* next = FLD(void*, self, 0x18);
    if (next)
        return fn_8014880C(next);
    return 0;
}
