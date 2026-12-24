// ig unit .text 0x80118648-0x801188B0
// Temporary-probe creator and destructor of the class holding eight
// references (0x3C bytes).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" char lbl_80219478[];

struct Probe {
    void* vtable;   /* 0x00 */
    igU32 refCount; /* 0x04 */
    igObject* _08;
    igObject* _0C;
    igU8 _10[8];
    igObject* _18;
    igObject* _1C;
    igObject* _20;
    igObject* _24;
    igU8 _28[0x34 - 0x28];
    igObject* _34;
    igObject* _38;
};

static inline void releaseRef(igObject* p) {
    if (p)
        p->release();
}

extern "C" void* fn_801186D8(Probe* p, igS32 flag) {
    igS16 keep = (igS16)flag;
    if (p) {
        p->vtable = lbl_80219478;
        releaseRef(p->_38);
        releaseRef(p->_34);
        releaseRef(p->_24);
        releaseRef(p->_20);
        releaseRef(p->_1C);
        releaseRef(p->_18);
        releaseRef(p->_0C);
        releaseRef(p->_08);
        if (keep > 0)
            __dl__8igObjectFPv(p);
    }
    return p;
}

extern "C" void* fn_80118648() {
    Probe* p = (Probe*)__nw__8igObjectFUlP12igMemoryPool(0x3C, 0);
    if (p) {
        __ct__8igObjectFv(p);
        p->vtable = lbl_80219478;
        p->_08 = 0;
        p->_0C = 0;
        p->_18 = 0;
        p->_1C = 0;
        p->_20 = 0;
        p->_24 = 0;
        p->_34 = 0;
        p->_38 = 0;
    }
    void* result = *(void**)((igU8*)p + lbl_802329D0->_390);
    fn_801186D8(p, 1);
    return result;
}
