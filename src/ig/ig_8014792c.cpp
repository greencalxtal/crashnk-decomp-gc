// ig unit .text 0x8014792C-0x80147ABC
// Temporary instance factory: construct, read the context slot, release the refs, free.
#include "ig/ig_twins.h"

extern "C" char lbl_801F2EFC[], lbl_8021F9BC[], lbl_8021F96C[];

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
    igObject* f14;
};

extern "C" void* fn_8014792C() {
    Obj* o = (Obj*)__nw__8igObjectFUlP12igMemoryPool(0x1C, 0);
    if (o) {
        __ct__8igObjectFv(o);
        o->vt = lbl_801F2EFC;
        o->f08 = 0;
        o->f0C = 0;
        o->f10 = 0;
        o->f14 = 0;
        o->vt = lbl_8021F9BC;
        o->vt = lbl_8021F96C;
    }
    void* result = *(void**)((char*)o + lbl_802329D0->_390);
    if (o) {
        o->vt = lbl_8021F96C;
        if (o) {
            o->vt = lbl_8021F9BC;
            if (o) {
                o->vt = lbl_801F2EFC;
                releaseSlot(&o->f14);
                releaseSlot(&o->f10);
                releaseSlot(&o->f0C);
                releaseSlot(&o->f08);
            }
        }
        __dl__8igObjectFPv(o);
    }
    return result;
}
