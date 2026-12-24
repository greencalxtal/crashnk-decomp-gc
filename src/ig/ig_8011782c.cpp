// ig unit .text 0x8011782C-0x80117ADC
// An index getter, and the temporary-probe creator and destructor of one
// named class.

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" char __vt__13igNamedObject[];
extern "C" char lbl_80219D14[];
extern "C" char lbl_80218990[];

static inline void releaseRef(igObject* p) {
    if (p)
        p->release();
}

extern "C" char lbl_802190D0[];

struct Indexed {
    igU8 _00[0x24];
    void* _24;
    igS32 _28;
};

struct Probe {
    void* vtable;     /* 0x00 */
    igU32 refCount;   /* 0x04 */
    igStringRef name; /* 0x08 */
    igObject* _0C;
    igObject* _10;
    igU8 _14[8];
    igObject* _1C;
    igObject* _20;
    igObject* _24;
    igU8 _28[0x40 - 0x28];
    igObject* _40;
};

extern "C" igS32 fn_8011782C(Indexed* self) {
    if (!self->_24)
        return -1;
    return self->_28;
}

extern "C" void* fn_801178F8(Probe* p, igS32 flag) {
    igS16 keep = (igS16)flag;
    if (p) {
        p->vtable = lbl_802190D0;
        releaseRef(p->_40);
        releaseRef(p->_24);
        releaseRef(p->_20);
        p->vtable = lbl_80218990;
        releaseRef(p->_1C);
        p->vtable = lbl_80219D14;
        releaseRef(p->_10);
        releaseRef(p->_0C);
        p->vtable = __vt__13igNamedObject;
        p->name.~igStringRef();
        if (keep > 0)
            __dl__8igObjectFPv(p);
    }
    return p;
}

extern "C" void* fn_80117848() {
    Probe* p = (Probe*)__nw__8igObjectFUlP12igMemoryPool(0x44, 0);
    if (p) {
        __ct__8igObjectFv(p);
        p->vtable = __vt__13igNamedObject;
        p->name._p = 0;
        p->vtable = lbl_80219D14;
        p->_0C = 0;
        p->_10 = 0;
        p->vtable = lbl_80218990;
        p->_1C = 0;
        p->vtable = lbl_802190D0;
        p->_20 = 0;
        p->_24 = 0;
        p->_40 = 0;
    }
    void* result = *(void**)((igU8*)p + lbl_802329D0->_390);
    fn_801178F8(p, 1);
    return result;
}
