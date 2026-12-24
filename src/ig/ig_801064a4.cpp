// ig unit .text 0x801064A4-0x80106560
// Temporary-object creator: reads the default slot of the engine globals.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

extern "C" char lbl_80217050[];

static void release_ref(void* p) {
    if (p) {
        igU32* rc = (igU32*)((char*)p + 0x4);
        *rc -= 1;
        if ((*rc & 0x7FFFFF) == 0)
            fn_800590E4((igObject*)p);
    }
}

extern "C" void* fn_801064A4() {
    igObject* obj = (igObject*)__nw__8igObjectFUlP12igMemoryPool(0x10, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        *(void**)obj = lbl_80217050;
        *(void**)((char*)obj + 0x8) = 0;
    }
    void* result = *(void**)((char*)obj + lbl_802329D0->_390);
    if (obj) {
        *(void**)obj = lbl_80217050;
        release_ref(*(void**)((char*)obj + 0x8));
        __dl__8igObjectFPv(obj);
    }
    return result;
}
