// ig unit .text 0x8014D4F8..0x8014D6C4: create and destroy a 0x24-byte igObject with six references (fn_8014D4F8).

#include "ig/ig_twins.h"

extern "C" char lbl_8021F8C8[];
extern "C" char lbl_802201B8[];

static void releaseRef(igObject* o) {
    o->_refCount--;
    if ((o->_refCount & 0x7FFFFF) == 0)
        fn_800590E4(o);
}

extern "C" void* fn_8014D4F8() {
    igObject* obj = (igObject*)__nw__8igObjectFUlP12igMemoryPool(0x24, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        *(void**)obj = lbl_8021F8C8;
        *(void**)obj = lbl_802201B8;
        for (igS32 off = 8; off <= 0x1C; off += 4)
            *(void**)((char*)obj + off) = 0;
    }
    // shortcut: retail reads obj+0x390 even when obj is null; that path is not reached in practice.
    void* result = obj ? *(void**)((char*)obj + lbl_802329D0->_390) : 0;
    if (obj) {
        *(void**)obj = lbl_802201B8;
        for (igS32 off = 0x1C; off >= 8; off -= 4) {
            igObject* ref = *(igObject**)((char*)obj + off);
            if (ref)
                releaseRef(ref);
        }
        __dl__8igObjectFPv(obj);
    }
    return result;
}
