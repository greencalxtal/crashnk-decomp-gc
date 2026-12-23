// Engine unit .text 0x80169F50..0x8016A00C (fn_80169F50): allocates a 0xC-byte
// engine object (vtable lbl_80224FF0, counted reference at +8), reads the
// default slot of the engine globals through it, then releases the object.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

extern "C" char lbl_80224FF0[];

/* Drops one reference of p (count at +4, destroyed at zero). */
static void release_ref(void* p) {
    if (p) {
        igU32* rc = (igU32*)((char*)p + 0x4);
        *rc -= 1;
        if ((*rc & 0x7FFFFF) == 0)
            fn_800590E4((igObject*)p);
    }
}

extern "C" void* fn_80169F50() {
    igObject* obj = (igObject*)__nw__8igObjectFUlP12igMemoryPool(0xC, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        *(void**)obj = lbl_80224FF0;
        *(void**)((char*)obj + 0x8) = 0;
    }
    void* result = *(void**)((char*)obj + lbl_802329D0->_390);
    if (obj) {
        *(void**)obj = lbl_80224FF0;
        release_ref(*(void**)((char*)obj + 0x8));
        __dl__8igObjectFPv(obj);
    }
    return result;
}
