// Engine unit .text 0x800DD010-0x800DD120 (fn_800DD010): builds a 0x10-byte
// named object (vtable lbl_80211468), reads the default-value slot at
// lbl_802329D0->_390, then releases its +0xC and +0x8 members and deletes it.
// Same shape as fn_800F269C.
// Equivalent, not matching: the dead first vtable store and the re-store before
// the release are dropped (as in fn_800F269C).
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_twins.h"

extern "C" {
extern char __vt__13igNamedObject[];
extern char lbl_80211468[];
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

extern "C" igU32 fn_800DD010(void) {
    igU8* obj = (igU8*)__nw__8igObjectFUlP12igMemoryPool(0x10, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        *(void**)obj = __vt__13igNamedObject;
        *(void**)(obj + 0x8) = 0;
        *(void**)obj = lbl_80211468;
        *(void**)(obj + 0xC) = 0;
    }
    igU32 value = *(igU32*)(obj + lbl_802329D0->_390);  // read before the null test, as retail does
    if (!obj)
        return value;

    *(void**)obj = lbl_80211468;
    releaseObject(*(void**)(obj + 0xC));
    *(void**)obj = __vt__13igNamedObject;
    releaseString(*(void**)(obj + 0x8));
    __dl__8igObjectFPv(obj);
    return value;
}
