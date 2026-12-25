// Engine unit .text 0x800F16D4..0x800F18D0 (fn_800F16D4): builds a 0x28-byte
// named object, reads the default-value slot at lbl_802329D0->_390 from it,
// then releases its +0x14..+0x24 objects, its +0x8 string and deletes it.
// Same shape as fn_800C71E8. Retail's vtable stores are kept as written.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_twins.h"

extern "C" {
extern char __vt__13igNamedObject[];
extern char lbl_801F7788[];
extern char lbl_80214028[];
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

extern "C" igU32 fn_800F16D4(void) {
    igU8* obj = (igU8*)__nw__8igObjectFUlP12igMemoryPool(0x28, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        *(void**)obj = __vt__13igNamedObject;
        *(void**)(obj + 0x8) = 0;
        *(void**)obj = lbl_801F7788;
        *(void**)obj = lbl_80214028;
        *(void**)(obj + 0x14) = 0;
        *(void**)(obj + 0x18) = 0;
        *(void**)(obj + 0x1C) = 0;
        *(void**)(obj + 0x20) = 0;
        *(void**)(obj + 0x24) = 0;
    }
    // Retail loads the slot before the NULL test (faults on a failed allocation).
    igU32 value = *(igU32*)(obj + lbl_802329D0->_390);
    if (!obj)
        return value;

    *(void**)obj = lbl_80214028;
    releaseObject(*(void**)(obj + 0x24));
    releaseObject(*(void**)(obj + 0x20));
    releaseObject(*(void**)(obj + 0x1C));
    releaseObject(*(void**)(obj + 0x18));
    releaseObject(*(void**)(obj + 0x14));
    *(void**)obj = lbl_801F7788;
    *(void**)obj = __vt__13igNamedObject;
    releaseString(*(void**)(obj + 0x8));
    __dl__8igObjectFPv(obj);
    return value;
}
