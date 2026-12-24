// ig unit .text 0x8014CC5C..0x8014CE08 (fn_8014CC5C): create and destroy a 0x1C-byte
// igObject with five references.

#include "ig/ig_twins.h"

extern "C" {
extern char lbl_802207C8[];
extern char lbl_80220238[];
}

static void releaseRef(void* p) {
    igObject* o = (igObject*)p;
    if (o) {
        o->_refCount--;
        if ((o->_refCount & 0x7FFFFF) == 0)
            fn_800590E4(o);
    }
}

extern "C" void* fn_8014CC5C() {
    igObject* obj = (igObject*)__nw__8igObjectFUlP12igMemoryPool(0x1C, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        *(void**)obj = lbl_802207C8;
        *(void**)((char*)obj + 0x8) = 0;
        *(void**)obj = lbl_80220238;
        *(void**)((char*)obj + 0xC) = 0;
        *(void**)((char*)obj + 0x10) = 0;
        *(void**)((char*)obj + 0x14) = 0;
        *(void**)((char*)obj + 0x18) = 0;
    }
    void* result = *(void**)((char*)obj + lbl_802329D0->_390);
    if (obj) {
        *(void**)obj = lbl_80220238;
        if ((char*)obj + 0x18 != 0)
            releaseRef(*(void**)((char*)obj + 0x18));
        if ((char*)obj + 0x14 != 0)
            releaseRef(*(void**)((char*)obj + 0x14));
        if ((char*)obj + 0x10 != 0)
            releaseRef(*(void**)((char*)obj + 0x10));
        if ((char*)obj + 0xC != 0)
            releaseRef(*(void**)((char*)obj + 0xC));
        *(void**)obj = lbl_802207C8;
        if ((char*)obj + 0x8 != 0)
            releaseRef(*(void**)((char*)obj + 0x8));
        __dl__8igObjectFPv(obj);
    }
    return result;
}
