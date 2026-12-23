// REL unit .text 0x17AF44..0x17AF88: calls slot +0x2C of the object held at +0x18.
// Returns 0 when the held pointer is null.
//
// EQUIVALENT, not matching: same calls as retail; register allocation differs.
#include "rel/meta_getter.h"

typedef s32 (*VFnHeld)(void* self, void* holder);

extern "C" s32 fn_1_17AF44(void* self) {
    void* holder = *(void**)((u8*)self + 0x18);
    void* p = *(void**)holder;
    if (!p) return 0;
    void** vt = *(void***)((u8*)p + 4);
    return ((VFnHeld)vt[0x2C / 4])(p, holder);
}
