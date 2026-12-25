// ig unit .text 0x801218F8-0x80121AC0
// fn_801218F8: default content of a 0x40-byte named class (shape of fn_800F16D4).

#include "ig/ig_twins.h"

extern "C" {
extern char __vt__13igNamedObject[];
extern char lbl_801F7788[];
extern char lbl_8021A4E0[];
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

/* Member destructor shape: retail tests the slot address, then its value. */
static inline void releaseSlot(void** slot) {
    if (slot)
        releaseObject(*slot);
}

static inline void releaseName(void** slot) {
    if (slot)
        releaseString(*slot);
}

extern "C" igU32 fn_801218F8(void) {
    igU8* obj = (igU8*)__nw__8igObjectFUlP12igMemoryPool(0x40, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        *(void**)obj = __vt__13igNamedObject;
        *(void**)(obj + 0x8) = 0;
        *(void**)obj = lbl_801F7788;
        *(void**)obj = lbl_8021A4E0;
        *(void**)(obj + 0x14) = 0;
        *(void**)(obj + 0x18) = 0;
        *(void**)(obj + 0x1C) = 0;
        *(void**)(obj + 0x3C) = 0;
    }
    igU32 value = *(igU32*)(obj + lbl_802329D0->_390);
    if (obj) {
        *(void**)obj = lbl_8021A4E0;
        releaseSlot((void**)(obj + 0x3C));
        releaseSlot((void**)(obj + 0x1C));
        releaseSlot((void**)(obj + 0x18));
        releaseSlot((void**)(obj + 0x14));
        *(void**)obj = lbl_801F7788;
        *(void**)obj = __vt__13igNamedObject;
        releaseName((void**)(obj + 0x8));
        __dl__8igObjectFPv(obj);
    }
    return value;
}
