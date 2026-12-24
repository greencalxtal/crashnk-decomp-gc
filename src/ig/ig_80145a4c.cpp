// ig unit .text 0x80145A4C-0x80145B70
// Temporary instance factory: construct, read the context slot, release the refs, free.
#include "ig/ig_twins.h"

extern "C" char lbl_8021F5F8[];

static inline void releaseSlot(igObject** slot) {
    if (slot) {
        if (*slot)
            (*slot)->release();
    }
}

struct Obj {
    void* vt;       // +0x00
    igU32 refCount; // +0x04
    igObject* f08;
    igObject* f0C;
    igObject* f10;
};

extern "C" void* fn_80145A4C() {
    Obj* o = (Obj*)__nw__8igObjectFUlP12igMemoryPool(0x20, 0);
    if (o) {
        __ct__8igObjectFv(o);
        o->vt = lbl_8021F5F8;
        o->f08 = 0;
        o->f0C = 0;
        o->f10 = 0;
    }
    void* result = *(void**)((char*)o + lbl_802329D0->_390);
    if (o) {
        o->vt = lbl_8021F5F8;
        releaseSlot(&o->f10);
        releaseSlot(&o->f0C);
        releaseSlot(&o->f08);
        __dl__8igObjectFPv(o);
    }
    return result;
}
