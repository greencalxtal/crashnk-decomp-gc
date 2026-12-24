// ig unit .text 0x8014DD18..0x8014DDD4: create, read one engine offset, destroy a 0x14-byte igObject (fn_8014DD18).

#include "ig/ig_twins.h"

extern "C" char lbl_80220B38[];

static void releaseRef(igObject* o) {
    o->_refCount--;
    if ((o->_refCount & 0x7FFFFF) == 0)
        fn_800590E4(o);
}

extern "C" void* fn_8014DD18() {
    igObject* obj = (igObject*)__nw__8igObjectFUlP12igMemoryPool(0x14, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        *(void**)obj = lbl_80220B38;
        *(void**)((char*)obj + 0x10) = 0;
    }
    // shortcut: retail reads obj+0x390 even when obj is null; that path is not reached in practice.
    void* result = obj ? *(void**)((char*)obj + lbl_802329D0->_390) : 0;
    if (obj) {
        *(void**)obj = lbl_80220B38;
        igObject* ref = *(igObject**)((char*)obj + 0x10);
        if (ref)
            releaseRef(ref);
        __dl__8igObjectFPv(obj);
    }
    return result;
}
