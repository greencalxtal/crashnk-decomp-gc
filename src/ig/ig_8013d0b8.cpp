// fn_8013D0B8: default-value factory of a 0x18-byte igNamedObject (same shape as fn_8012682C).
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
void* __nw__8igObjectFUlP12igMemoryPool(igU32 size, void* pool);
void __ct__8igObjectFv(void* self);
void __dl__8igObjectFPv(void* self);
extern char __vt__13igNamedObject[];
extern char lbl_801F7788[];
extern char lbl_8021DFE0[];
}

static inline void release(void* p) {
    if (p)
        ((igObject*)p)->release();
}
static inline void releaseString(char* s) {
    if (s) {
        igStringHeader* h = (igStringHeader*)(s - 8);
        if (--h->count == 0)
            fn_8006BD54(h->block, h);
    }
}

extern "C" igU32 fn_8013D0B8() {
    char* p = (char*)__nw__8igObjectFUlP12igMemoryPool(0x18, 0);
    if (p) {
        __ct__8igObjectFv(p);
        *(void**)p = __vt__13igNamedObject;
        *(igU32*)(p + 8) = 0;
        *(void**)p = lbl_801F7788;
        *(void**)p = lbl_8021DFE0;
        *(igU32*)(p + 0x14) = 0;
    }
    // shortcut: retail reads the slot even when the allocation failed
    igU32 value = 0;
    if (p) {
        value = *(igU32*)(p + lbl_802329D0->_390);
        *(void**)p = lbl_8021DFE0;
        release(*(void**)(p + 0x14));
        *(void**)p = lbl_801F7788;
        *(void**)p = __vt__13igNamedObject;
        releaseString(*(char**)(p + 8));
        __dl__8igObjectFPv(p);
    }
    return value;
}
