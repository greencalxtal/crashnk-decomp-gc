// ig unit .text 0x8003A7BC-0x8003A878: temp object with a string field; read a field, destroy it.
#include "ig/ig_object.h"

extern "C" {
void* __nw__8igObjectFUlP12igMemoryPool(igU32 size, igU32 pool);
void __ct__8igObjectFv(void* self);
void __dl__8igObjectFPv(void* self);
void fn_8006BD54(void* block, void* header);
extern char lbl_801F6178[];
}

extern "C" igU32 fn_8003A7BC(void) {
    void* o = __nw__8igObjectFUlP12igMemoryPool(0xC, 0);
    if (o) {
        __ct__8igObjectFv(o);
        *(void**)o = lbl_801F6178;
        *(void**)((char*)o + 8) = 0;
    }
    igU32 v = *(igU32*)((char*)o + lbl_802329D0->_390);
    if (o) {
        *(void**)o = lbl_801F6178;
        char* p = *(char**)((char*)o + 8);
        if (p) {
            igStringHeader* h = (igStringHeader*)(p - 8);
            if (--h->count == 0)
                fn_8006BD54(h->block, h);
        }
        __dl__8igObjectFPv(o);
    }
    return v;
}
