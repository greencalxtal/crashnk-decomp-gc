// ig unit .text 0x8004F6A8-0x8004F728: releases the two globals lbl_802334EC and lbl_802334F0 through fn_8004F7CC,
// clears them, then calls the 0x140 slot of pool.
#include "ig/ig_object.h"

#define VFN(p, off) (*(void**)(*(igU8**)(p) + (off)))

extern "C" void* lbl_802334EC;
extern "C" void* lbl_802334F0;
extern "C" void* fn_8004F7CC(void* p, igS16 flags);

extern "C" void fn_8004F6A8(void* pool) {
    fn_8004F7CC(lbl_802334EC, 1);
    fn_8004F7CC(lbl_802334F0, 1);
    lbl_802334EC = 0;
    lbl_802334F0 = 0;
    ((void (*)(void*))VFN(pool, 0x140))(pool);
}
