// ig unit .text 0x80147330-0x80147474
// Temporary instance factory: construct, read the context slot, release the refs, free.
#include "ig/ig_twins.h"

extern "C" char lbl_80205C78[], lbl_8021F7B8[];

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

extern "C" void* fn_80147330() {
    Obj* o = (Obj*)__nw__8igObjectFUlP12igMemoryPool(0x14, 0);
    if (o) {
        __ct__8igObjectFv(o);
        o->vt = lbl_80205C78;
        o->f08 = 0;
        o->vt = lbl_8021F7B8;
        o->f0C = 0;
        o->f10 = 0;
    }
    void* result = *(void**)((char*)o + lbl_802329D0->_390);
    if (o) {
        o->vt = lbl_8021F7B8;
        releaseSlot(&o->f10);
        releaseSlot(&o->f0C);
        if (o) {
            o->vt = lbl_80205C78;
            releaseSlot(&o->f08);
        }
        __dl__8igObjectFPv(o);
    }
    return result;
}
