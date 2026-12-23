// REL unit .text 0x17B69C..0x17B6DC: virtual query on the object itself (slot +0x50).
// Returns 1 when the slot result is negative or 0/1 (signed value < 2), else 0.
//
// EQUIVALENT, not matching: the retail srwi/adde pair computes (x < 2) as a
// signed compare; written as that compare.
#include "rel/meta_getter.h"

typedef s32 (*VFnSelf)(void* self);

extern "C" s32 fn_1_17B69C(void* self) {
    void** vt = *(void***)self;
    s32 x = ((VFnSelf)vt[0x50 / 4])(self);
    return (s32)x < 2;
}
