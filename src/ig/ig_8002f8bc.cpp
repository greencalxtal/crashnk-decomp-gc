// ig unit .text 0x8002F8BC-0x8002FAB0: temporary probe object with seven reference slots.
// Retail names unknown; functions keep their fn_ symbols.
#include "ig/ig_twins.h"

extern "C" char lbl_801F38CC[];

/* The slot-address test is retail's (inlined destructor of a member). */
static inline void releaseSlot(igObject** slot) {
    if (slot && *slot)
        (*slot)->release();
}

struct Probe38 {
    void* vtable;    /* +0x00 */
    igU32 refCount;  /* +0x04 */
    igObject* ref08;
    igObject* ref0C;
    igObject* ref10;
    igObject* ref14;
    igU8 _18[8];
    igObject* ref20;
    igObject* ref24;
    igObject* ref28;
};

extern "C" void* fn_8002F8BC() {
    Probe38* p = (Probe38*)__nw__8igObjectFUlP12igMemoryPool(0x38, 0);
    if (p) {
        __ct__8igObjectFv(p);
        p->vtable = lbl_801F38CC;
        p->ref08 = 0;
        p->ref0C = 0;
        p->ref10 = 0;
        p->ref14 = 0;
        p->ref20 = 0;
        p->ref24 = 0;
        p->ref28 = 0;
    }
    void* result = *(void**)((igU8*)p + lbl_802329D0->_390);
    if (p) {
        p->vtable = lbl_801F38CC;
        releaseSlot(&p->ref28);
        releaseSlot(&p->ref24);
        releaseSlot(&p->ref20);
        releaseSlot(&p->ref14);
        releaseSlot(&p->ref10);
        releaseSlot(&p->ref0C);
        releaseSlot(&p->ref08);
        __dl__8igObjectFPv(p);
    }
    return result;
}
