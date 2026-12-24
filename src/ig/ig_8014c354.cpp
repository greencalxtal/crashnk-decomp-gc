// ig unit .text 0x8014C354..0x8014C490 (fn_8014C354): create and destroy a 0x64-byte
// igObject with three references and an embedded sub-object at +0x24.

#include "ig/ig_twins.h"

extern "C" {
extern char lbl_80221670[];
extern char lbl_802202F0[];
void fn_800A66FC(void* p);
}

static void releaseRef(void* p) {
    igObject* o = (igObject*)p;
    if (o) {
        o->_refCount--;
        if ((o->_refCount & 0x7FFFFF) == 0)
            fn_800590E4(o);
    }
}

extern "C" void* fn_8014C354() {
    igObject* obj = (igObject*)__nw__8igObjectFUlP12igMemoryPool(0x64, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        *(void**)obj = lbl_80221670;
        *(void**)obj = lbl_802202F0;
        *(void**)((char*)obj + 0x10) = 0;
        *(void**)((char*)obj + 0x14) = 0;
        *(void**)((char*)obj + 0x20) = 0;
        fn_800A66FC((char*)obj + 0x24);
    }
    void* result = *(void**)((char*)obj + lbl_802329D0->_390);
    if (obj) {
        *(void**)obj = lbl_802202F0;
        if ((char*)obj + 0x20 != 0)
            releaseRef(*(void**)((char*)obj + 0x20));
        if ((char*)obj + 0x14 != 0)
            releaseRef(*(void**)((char*)obj + 0x14));
        if ((char*)obj + 0x10 != 0)
            releaseRef(*(void**)((char*)obj + 0x10));
        __dl__8igObjectFPv(obj);
    }
    return result;
}
