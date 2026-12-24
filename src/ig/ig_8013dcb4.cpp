// fn_8013DCB4: default-value factory of a 0x1C-byte class (two strings, three references).
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
void* __nw__8igObjectFUlP12igMemoryPool(igU32 size, void* pool);
void __ct__8igObjectFv(void* self);
void __dl__8igObjectFPv(void* self);
extern char lbl_8021DF54[];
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

extern "C" igU32 fn_8013DCB4() {
    char* p = (char*)__nw__8igObjectFUlP12igMemoryPool(0x1C, 0);
    if (p) {
        __ct__8igObjectFv(p);
        *(void**)p = lbl_8021DF54;
        *(void**)(p + 0x08) = 0;
        *(void**)(p + 0x0C) = 0;
        *(void**)(p + 0x10) = 0;
        *(void**)(p + 0x14) = 0;
        *(void**)(p + 0x18) = 0;
    }
    // shortcut: retail reads the slot even when the allocation failed
    igU32 value = 0;
    if (p) {
        value = *(igU32*)(p + lbl_802329D0->_390);
        *(void**)p = lbl_8021DF54;
        release(*(void**)(p + 0x18));
        releaseString(*(char**)(p + 0x14));
        releaseString(*(char**)(p + 0x10));
        release(*(void**)(p + 0x0C));
        release(*(void**)(p + 0x08));
        __dl__8igObjectFPv(p);
    }
    return value;
}
