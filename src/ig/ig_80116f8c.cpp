// ig unit .text 0x80116F8C-0x80117178
// Temporary named probe object; returns one default-value slot.

#include "ig/ig_twins.h"

extern "C" char __vt__13igNamedObject[];
extern "C" char lbl_80219D14[];
extern "C" char lbl_80218990[];

static inline void releaseRef(igObject* p) {
    if (p)
        p->release();
}

extern "C" char lbl_80218FC0[];

struct Probe {
    void* vtable;     /* 0x00 */
    igU32 refCount;   /* 0x04 */
    igStringRef name; /* 0x08 */
    igObject* _0C;
    igObject* _10;
    igU8 _14[8];
    igObject* _1C;
    igObject* _20;
};

extern "C" void* fn_80116F8C() {
    Probe* p = (Probe*)__nw__8igObjectFUlP12igMemoryPool(0x24, 0);
    if (p) {
        __ct__8igObjectFv(p);
        p->vtable = __vt__13igNamedObject;
        p->name._p = 0;
        p->vtable = lbl_80219D14;
        p->_0C = 0;
        p->_10 = 0;
        p->vtable = lbl_80218990;
        p->_1C = 0;
        p->vtable = lbl_80218FC0;
        p->_20 = 0;
    }
    void* result = *(void**)((igU8*)p + lbl_802329D0->_390);
    if (p) {
        p->vtable = lbl_80218FC0;
        releaseRef(p->_20);
        p->vtable = lbl_80218990;
        releaseRef(p->_1C);
        p->vtable = lbl_80219D14;
        releaseRef(p->_10);
        releaseRef(p->_0C);
        p->vtable = __vt__13igNamedObject;
        p->name.~igStringRef();
        __dl__8igObjectFPv(p);
    }
    return result;
}
