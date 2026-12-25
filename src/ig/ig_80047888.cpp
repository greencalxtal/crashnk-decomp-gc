// ig unit .text 0x80047888-0x800479E0
// Engine unit: temporary probe object with four reference slots (fn_80047888).
#include "ig/ig_twins.h"

extern "C" char lbl_801F7D14[];

static inline void releaseRef(void* p) {
    if (p) ((igObject*)p)->release();
}

struct Probe47888 {
    void* vtable;      /* +0x00 */
    igU32 refCount;    /* +0x04 */
    igU8 _08[8];
    igObject* ref10;
    igObject* ref14;
    igObject* ref18;
    igObject* ref1C;
};

extern "C" void* fn_80047888() {
    Probe47888* p = (Probe47888*)__nw__8igObjectFUlP12igMemoryPool(0x20, 0);
    if (p) {
        __ct__8igObjectFv(p);
        p->vtable = lbl_801F7D14;
        p->ref10 = 0;
        p->ref14 = 0;
        p->ref18 = 0;
        p->ref1C = 0;
    }
    void* result = *(void**)((igU8*)p + lbl_802329D0->_390);
    if (p) {
        p->vtable = lbl_801F7D14;
        releaseRef(p->ref1C);
        releaseRef(p->ref18);
        releaseRef(p->ref14);
        releaseRef(p->ref10);
        __dl__8igObjectFPv(p);
    }
    return result;
}
