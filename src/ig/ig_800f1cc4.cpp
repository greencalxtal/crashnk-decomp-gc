// Engine unit .text 0x800F1CC4..0x800F1D80 (fn_800F1CC4): builds a 0x14-byte
// named object, reads the default-value slot at lbl_802329D0->_390 from it,
// then releases its +0xC object and deletes it.
// Equivalent, not matching: the retail code's second vtable store (the same
// value as the first) is dropped.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_twins.h"

extern "C" char lbl_80214208[];

static void releaseObject(void* p) {
    if (p)
        ((igObject*)p)->release();
}

extern "C" igU32 fn_800F1CC4(void) {
    igU8* obj = (igU8*)__nw__8igObjectFUlP12igMemoryPool(0x14, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        *(void**)obj = lbl_80214208;
        *(void**)(obj + 0xC) = 0;
    }
    // Retail loads the slot before the NULL test (faults on a failed allocation).
    igU32 value = *(igU32*)(obj + lbl_802329D0->_390);
    if (!obj)
        return value;

    releaseObject(*(void**)(obj + 0xC));
    __dl__8igObjectFPv(obj);
    return value;
}
