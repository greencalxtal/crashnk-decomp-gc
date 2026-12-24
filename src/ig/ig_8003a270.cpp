// ig unit .text 0x8003A270-0x8003A334: allocate a 0x34 object, init, read a field, release its string, free it.
#include "ig/ig_object.h"

extern "C" {
void* __nw__8igObjectFUlP12igMemoryPool(igU32 size, igMemoryPool* pool);
void __dl__8igObjectFPv(void* self);
void fn_80055B50(void* self);
void fn_8006BD54(void* block, void* header);
extern char lbl_801F606C[];
extern char lbl_801F9E10[];
}

static void releaseStr(void* p) {
    if (p) {
        igStringHeader* h = (igStringHeader*)((char*)p - 8);
        if (--h->count == 0)
            fn_8006BD54(h->block, h);
    }
}

extern "C" igU32 fn_8003A270(void) {
    char* obj = (char*)__nw__8igObjectFUlP12igMemoryPool(0x34, 0);
    if (obj) {
        fn_80055B50(obj);
        *(void**)obj = lbl_801F606C;
    }
    igU32 v = *(igU32*)(obj + lbl_802329D0->_390);
    if (obj) {
        *(void**)obj = lbl_801F606C;
        *(void**)obj = lbl_801F9E10;
        releaseStr(*(void**)(obj + 0xC));
        __dl__8igObjectFPv(obj);
    }
    return v;
}
