// ig unit .text 0x800386C4-0x80038824: allocate a 0x34 named object, fill it, read a field, release it.
#include "ig/ig_object.h"

extern "C" {
void* __nw__8igObjectFUlP12igMemoryPool(igU32 size, igMemoryPool* pool);
void __ct__8igObjectFv(void* self);
void __dl__8igObjectFPv(void* self);
extern char __vt__13igNamedObject[];
extern char lbl_801F2F50[];
extern char lbl_801F5940[];
}

extern "C" igU32 fn_800386C4(void) {
    char* obj = (char*)__nw__8igObjectFUlP12igMemoryPool(0x34, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        *(void**)obj = __vt__13igNamedObject;
        *(void**)(obj + 0x8) = 0;
        *(void**)obj = lbl_801F2F50;
        *(void**)obj = lbl_801F5940;
        *(void**)(obj + 0x24) = 0;
        *(void**)(obj + 0x2C) = 0;
    }
    igU32 value = *(igU32*)(obj + lbl_802329D0->_390);
    if (obj) {
        *(void**)obj = lbl_801F5940;
        if (*(void**)(obj + 0x2C)) {
            igU32* r = *(igU32**)(obj + 0x2C);
            if (r) {
                if (!(--r[1] & 0x7FFFFF)) fn_800590E4((igObject*)r);
            }
        }
        if (*(void**)(obj + 0x24)) {
            igU32* r = *(igU32**)(obj + 0x24);
            if (r) {
                if (!(--r[1] & 0x7FFFFF)) fn_800590E4((igObject*)r);
            }
        }
        *(void**)obj = lbl_801F2F50;
        *(void**)obj = __vt__13igNamedObject;
        if (*(void**)(obj + 0x8)) {
            igStringHeader* h = (igStringHeader*)(*(char**)(obj + 0x8) - 8);
            if (--h->count == 0)
                fn_8006BD54(h->block, h);
        }
        __dl__8igObjectFPv(obj);
    }
    return value;
}
