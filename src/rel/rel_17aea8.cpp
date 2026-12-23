// REL unit .text 0x17AEA8..0x17AF44: indexed query on the object held at +0x18.
// Index 0..2 maps to slot 1..3 of the held object's vtable (+0x28); any other
// index returns -1. Returns 0 when the slot answers 1, else -1.
//
// EQUIVALENT, not matching: same calls and branches as retail; the switch is
// written as a range check and an index shift.
#include "rel/meta_getter.h"

typedef s32 (*VFnQuery)(void* self, void* holder, s32 idx);

extern "C" s32 fn_1_17AEA8(void* self, void* unused, s32 idx) {
    if (idx < 0 || idx > 2) return -1;
    void* holder = *(void**)((u8*)self + 0x18);
    void* p = *(void**)holder;
    u8 x = 0; // retail loads 0 when the held pointer is null
    if (p) {
        void** vt = *(void***)((u8*)p + 4);
        x = (u8)((VFnQuery)vt[0x28 / 4])(p, holder, idx + 1);
    }
    return x == 1 ? 0 : -1;
}
