// fn_8014205C trims a list's storage; fn_80142090: default-value factory of a 0x24-byte class.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
void* __nw__8igObjectFUlP12igMemoryPool(igU32 size, void* pool);
void __ct__8igObjectFv(void* self);
void __dl__8igObjectFPv(void* self);
extern char __vt__13igNamedObject[];
extern char lbl_8021EDE8[];
extern char lbl_8021EB20[];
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

extern "C" void fn_8014205C(igContainer* self) {
    if (self->_0C > self->_08)
        fn_800281F0(self, self->_08, 0x28);
}

extern "C" igU32 fn_80142090() {
    char* p = (char*)__nw__8igObjectFUlP12igMemoryPool(0x24, 0);
    if (p) {
        __ct__8igObjectFv(p);
        *(void**)p = __vt__13igNamedObject;
        *(void**)(p + 0x08) = 0;
        *(void**)p = lbl_8021EDE8;
        *(void**)(p + 0x14) = 0;
        *(void**)p = lbl_8021EB20;
        *(void**)(p + 0x1C) = 0;
        *(void**)(p + 0x20) = 0;
    }
    // shortcut: retail reads the slot even when the allocation failed
    igU32 value = 0;
    if (p) {
        value = *(igU32*)(p + lbl_802329D0->_390);
        *(void**)p = lbl_8021EB20;
        release(*(void**)(p + 0x20));
        release(*(void**)(p + 0x1C));
        *(void**)p = lbl_8021EDE8;
        release(*(void**)(p + 0x14));
        *(void**)p = __vt__13igNamedObject;
        releaseString(*(char**)(p + 8));
        __dl__8igObjectFPv(p);
    }
    return value;
}
