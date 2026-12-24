// Default-value factory of a 0x388-byte igNamedObject (same shape as fn_8013D0B8).
// Flags: cflags_engine (GC/2.7).
#include "ig/ig_object.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VF(p, off) (*(void**)(*(igU8**)(p) + (off)))

extern "C" {
void* __nw__8igObjectFUlP12igMemoryPool(igU32 size, void* pool);
void __ct__8igObjectFv(void* self);
void __dl__8igObjectFPv(void* self);
extern char __vt__13igNamedObject[];
extern char lbl_801FCF18[];
extern char lbl_801F6A88[];
}

static inline void releaseObject(void* p) {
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

extern "C" igU32 fn_8003EF04() {
    char* p = (char*)__nw__8igObjectFUlP12igMemoryPool(0x388, 0);
    if (p) {
        __ct__8igObjectFv(p);
        *(void**)p = __vt__13igNamedObject;
        *(igU32*)(p + 8) = 0;
        *(void**)p = lbl_801FCF18;
        *(void**)p = lbl_801F6A88;
        *(igU32*)(p + 0x380) = 0;
    }
    // retail reads the slot before the null test
    igU32 value = *(igU32*)(p + lbl_802329D0->_390);
    if (p) {
        *(void**)p = lbl_801F6A88;
        releaseObject(*(void**)(p + 0x380));
        *(void**)p = lbl_801FCF18;
        *(void**)p = __vt__13igNamedObject;
        releaseString(*(char**)(p + 8));
        __dl__8igObjectFPv(p);
    }
    return value;
}
