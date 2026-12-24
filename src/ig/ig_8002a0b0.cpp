// Engine unit .text 0x8002A0B0..0x8002A208: temporary probe object with four reference slots (fn_8002A0B0).
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

extern "C" char lbl_801F2EFC[];

static inline void dropRef(igObject** slot) {
    if (slot != 0 && *slot != 0)
        (*slot)->release();
}

struct Probe8002A0B0 {
    void* vtable;
    igU32 refCount;
    igObject* ref08;
    igObject* ref0C;
    igObject* ref10;
    igObject* ref14;
    igU8 _18[4];
};

extern "C" void* fn_8002A0B0() {
    Probe8002A0B0* p = (Probe8002A0B0*)__nw__8igObjectFUlP12igMemoryPool(0x1C, 0);
    if (p) {
        __ct__8igObjectFv(p);
        p->vtable = lbl_801F2EFC;
        p->ref08 = 0;
        p->ref0C = 0;
        p->ref10 = 0;
        p->ref14 = 0;
    }
    void* result = *(void**)((char*)p + lbl_802329D0->_390);
    if (p) {
        p->vtable = lbl_801F2EFC;
        dropRef(&p->ref14);
        dropRef(&p->ref10);
        dropRef(&p->ref0C);
        dropRef(&p->ref08);
        __dl__8igObjectFPv(p);
    }
    return result;
}
