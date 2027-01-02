// ig unit .text 0x8014C83C..0x8014C96C (fn_8014C83C): create and destroy a 0x18-byte
// igObject with three references.

#include "ig/ig_twins.h"

extern "C" {
extern char lbl_80221670[];
extern char lbl_80220298[];
}

static void releaseRef(void* p) {
    igObject* o = (igObject*)p;
    if (o) {
        o->_refCount--;
        if ((o->_refCount & 0x7FFFFF) == 0)
            fn_800590E4(o);
    }
}

extern "C" void* fn_8014C83C() {
    igObject* obj = (igObject*)__nw__8igObjectFUlP12igMemoryPool(0x18, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        *(void**)obj = lbl_80221670;
        *(void**)obj = lbl_80220298;
        *(void**)((char*)obj + 0xC) = 0;
        *(void**)((char*)obj + 0x10) = 0;
        *(void**)((char*)obj + 0x14) = 0;
    }
    void* result = *(void**)((char*)obj + lbl_802329D0->_390);
    if (obj) {
        *(void**)obj = lbl_80220298;
        if ((unsigned)obj + 0x14 != 0)
            releaseRef(*(void**)((char*)obj + 0x14));
        if ((unsigned)obj + 0x10 != 0)
            releaseRef(*(void**)((char*)obj + 0x10));
        if ((unsigned)obj + 0xC != 0)
            releaseRef(*(void**)((char*)obj + 0xC));
        __dl__8igObjectFPv(obj);
    }
    return result;
}
