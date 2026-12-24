// Engine unit .text 0x80149B3C..0x80149C94: temporary probe object with four reference slots (fn_80149B3C).
#include "ig/ig_twins.h"

extern "C" char lbl_8021FB28[];

static inline void releaseRef(void* p) {
    if (p) ((igObject*)p)->release();
}

struct ProbeF {
    void* vtable;      /* +0x00 */
    igU32 refCount;    /* +0x04 */
    igU8 _08[4];
    igObject* ref0C;
    igObject* ref10;
    igObject* ref14;
    igU8 _18[4];
    igObject* ref1C;
};

extern "C" void* fn_80149B3C() {
    ProbeF* p = (ProbeF*)__nw__8igObjectFUlP12igMemoryPool(0x24, 0);
    if (p) {
        __ct__8igObjectFv(p);
        p->vtable = lbl_8021FB28;
        p->ref0C = 0;
        p->ref10 = 0;
        p->ref14 = 0;
        p->ref1C = 0;
    }
    void* result = *(void**)((igU8*)p + lbl_802329D0->_390);
    if (p) {
        releaseRef(p->ref1C);
        releaseRef(p->ref14);
        releaseRef(p->ref10);
        releaseRef(p->ref0C);
        __dl__8igObjectFPv(p);
    }
    return result;
}
