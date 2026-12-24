// ig unit .text 0x80146184-0x80146258
// Temporary instance factory: construct, read the context slot, release the refs, free.
#include "ig/ig_twins.h"

extern "C" char lbl_80221670[], lbl_8021FB78[], lbl_8021F340[];

static inline void releaseSlot(igObject** slot) {
    if (slot) {
        if (*slot)
            (*slot)->release();
    }
}

struct Obj {
    void* vt;       // +0x00
    igU32 refCount; // +0x04
    char _08[0x20];
    igObject* f28;
};

extern "C" void* fn_80146184() {
    Obj* o = (Obj*)__nw__8igObjectFUlP12igMemoryPool(0x2C, 0);
    if (o) {
        __ct__8igObjectFv(o);
        o->vt = lbl_80221670;
        o->vt = lbl_8021FB78;
        o->vt = lbl_8021F340;
        o->f28 = 0;
    }
    void* result = *(void**)((char*)o + lbl_802329D0->_390);
    if (o) {
        o->vt = lbl_8021F340;
        releaseSlot(&o->f28);
        __dl__8igObjectFPv(o);
    }
    return result;
}
