// Engine unit .text 0x80149274..0x8014934C: temporary probe object; returns one default-value slot (fn_80149274).
#include "ig/ig_twins.h"

extern "C" char lbl_8021EAD0[];
extern "C" char lbl_80220E40[];

static inline void releaseRef(void* p) {
    if (p) ((igObject*)p)->release();
}

struct ProbeB {
    void* vtable;     /* +0x00 */
    igU32 refCount;   /* +0x04 */
    igObject* ref08;  /* +0x08 */
    igU8 _0C[0x24 - 0x0C];
};

extern "C" void* fn_80149274() {
    ProbeB* p = (ProbeB*)__nw__8igObjectFUlP12igMemoryPool(0x24, 0);
    if (p) {
        __ct__8igObjectFv(p);
        p->vtable = lbl_80220E40;
        p->ref08 = 0;
        p->vtable = lbl_8021EAD0;
    }
    void* result = *(void**)((igU8*)p + lbl_802329D0->_390);
    if (p) {
        p->vtable = lbl_8021EAD0;
        p->vtable = lbl_80220E40;
        releaseRef(p->ref08);
        __dl__8igObjectFPv(p);
    }
    return result;
}
