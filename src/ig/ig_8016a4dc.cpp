// Engine unit .text 0x8016A4DC..0x8016A5D8 (fn_8016A4DC): allocates a 0x10-byte
// engine object with two counted references (+8, +0xC), reads the default slot
// of the engine globals through it, then releases it. The first vtable store is
// overwritten by the second, as in retail.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

extern "C" char lbl_80225114[];
extern "C" char lbl_80225040[];

/* Drops one reference of p (count at +4, destroyed at zero). */
static void release_ref(void* p) {
    if (p) {
        igU32* rc = (igU32*)((char*)p + 0x4);
        *rc -= 1;
        if ((*rc & 0x7FFFFF) == 0)
            fn_800590E4((igObject*)p);
    }
}

extern "C" void* fn_8016A4DC() {
    igObject* obj = (igObject*)__nw__8igObjectFUlP12igMemoryPool(0x10, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        *(void**)obj = lbl_80225114;
        *(void**)obj = lbl_80225040;
        *(igU32*)((char*)obj + 0x8) = 0;
        *(igU32*)((char*)obj + 0xC) = 0;
    }
    void* result = *(void**)((char*)obj + lbl_802329D0->_390);
    if (obj) {
        *(void**)obj = lbl_80225040;
        release_ref(*(void**)((char*)obj + 0xC));
        release_ref(*(void**)((char*)obj + 0x8));
        __dl__8igObjectFPv(obj);
    }
    return result;
}
