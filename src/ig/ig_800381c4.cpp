// ig unit .text 0x800381C4-0x80038358: allocate a 0x2C named object, fill it, read a field, release it.
#include "ig/ig_object.h"

extern "C" {
void* __nw__8igObjectFUlP12igMemoryPool(igU32 size, igMemoryPool* pool);
void __ct__8igObjectFv(void* self);
void __dl__8igObjectFPv(void* self);
void fn_8006BD54(void* block, void* header);
extern char __vt__13igNamedObject[];
extern char lbl_801F2F50[];
extern char lbl_801F57A8[];
}

static void releaseStr(void* p) {
    if (p) {
        igStringHeader* h = (igStringHeader*)((char*)p - 8);
        if (--h->count == 0)
            fn_8006BD54(h->block, h);
    }
}

extern "C" igU32 fn_800381C4(void) {
    char* obj = (char*)__nw__8igObjectFUlP12igMemoryPool(0x2C, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        *(void**)obj = __vt__13igNamedObject;
        *(void**)(obj + 0x8) = 0;
        *(void**)obj = lbl_801F2F50;
        *(void**)obj = lbl_801F57A8;
        *(void**)(obj + 0x1C) = 0;
        *(void**)(obj + 0x20) = 0;
        *(void**)(obj + 0x28) = 0;
    }
    igU32 value = *(igU32*)(obj + lbl_802329D0->_390);
    if (obj) {
        *(void**)obj = lbl_801F57A8;
        releaseStr(*(void**)(obj + 0x28));
        releaseStr(*(void**)(obj + 0x20));
        releaseStr(*(void**)(obj + 0x1C));
        *(void**)obj = lbl_801F2F50;
        *(void**)obj = __vt__13igNamedObject;
        releaseStr(*(void**)(obj + 0x8));
        __dl__8igObjectFPv(obj);
    }
    return value;
}
