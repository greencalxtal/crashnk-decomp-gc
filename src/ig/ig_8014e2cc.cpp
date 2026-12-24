// ig unit .text 0x8014E2CC..0x8014E394: create, read one engine offset, destroy a 0xC-byte igObject (fn_8014E2CC).

#include "ig/ig_twins.h"

extern "C" char lbl_8021F8C8[];
extern "C" char lbl_80220A50[];

static void releaseRef(igObject* o) {
    o->_refCount--;
    if ((o->_refCount & 0x7FFFFF) == 0)
        fn_800590E4(o);
}

extern "C" void* fn_8014E2CC() {
    igObject* obj = (igObject*)__nw__8igObjectFUlP12igMemoryPool(0xC, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        *(void**)obj = lbl_8021F8C8;
        *(void**)obj = lbl_80220A50;
        *(void**)((char*)obj + 8) = 0;
    }
    // shortcut: retail reads obj+0x390 even when obj is null; that path is not reached in practice.
    void* result = obj ? *(void**)((char*)obj + lbl_802329D0->_390) : 0;
    if (obj) {
        *(void**)obj = lbl_80220A50;
        igObject* ref = *(igObject**)((char*)obj + 8);
        if (ref)
            releaseRef(ref);
        __dl__8igObjectFPv(obj);
    }
    return result;
}
