// Engine unit .text 0x800F269C..0x800F27AC (fn_800F269C): builds a 0x2C-byte
// named object, reads the default-value slot at lbl_802329D0->_390 from it,
// then releases its +0xC object, its +0x8 string and deletes it.
// Equivalent, not matching: retail stores __vt__13igNamedObject as a dead
// first store, and re-stores the final vtable before the release (dropped).
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_twins.h"

extern "C" {
extern char __vt__13igNamedObject[];
extern char lbl_80214468[];
}

static void releaseObject(void* p) {
    if (p)
        ((igObject*)p)->release();
}

static void releaseString(void* p) {
    if (p) {
        igStringHeader* h = (igStringHeader*)((igU8*)p - 8);
        if (--h->count == 0)
            fn_8006BD54(h->block, h);
    }
}

extern "C" igU32 fn_800F269C(void) {
    igU8* obj = (igU8*)__nw__8igObjectFUlP12igMemoryPool(0x2C, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        *(void**)obj = __vt__13igNamedObject;
        *(void**)(obj + 0x8) = 0;
        *(void**)obj = lbl_80214468;
        *(void**)(obj + 0xC) = 0;
    }
    // Retail loads the slot before the NULL test (faults on a failed allocation).
    igU32 value = *(igU32*)(obj + lbl_802329D0->_390);
    if (!obj)
        return value;

    *(void**)obj = lbl_80214468;
    releaseObject(*(void**)(obj + 0xC));
    *(void**)obj = __vt__13igNamedObject;
    releaseString(*(void**)(obj + 0x8));
    __dl__8igObjectFPv(obj);
    return value;
}
