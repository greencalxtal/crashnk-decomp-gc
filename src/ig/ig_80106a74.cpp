// ig unit .text 0x80106A74-0x80106EDC
// Temporary-probe creator and destructor of one named class.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" char __vt__13igNamedObject[];
extern "C" char lbl_80219D14[];
extern "C" char lbl_80218990[];
extern "C" char lbl_80216F78[];

/* Counted reference member. */
struct IgRef {
    igObject* p;
    ~IgRef() {
        if (p)
            p->release();
    }
};

struct Probe {
    void* vtable;     /* 0x00 */
    igU32 refCount;   /* 0x04 */
    igStringRef name; /* 0x08 */
    IgRef _0C;
    IgRef _10;
    igU8 _14[8];
    IgRef _1C;
    IgRef _20;
    IgRef _24;
    IgRef _28;
    IgRef _2C;
    IgRef _30;
    igU8 _34[4];
    IgRef _38;
    IgRef _3C;
    IgRef _40;
    IgRef _44;
    IgRef _48;
    igU8 _4C[8];
    IgRef _54;
    IgRef _58;
};

extern "C" void* fn_80106B48(Probe* p, igS32 flag);

extern "C" void* fn_80106A74() {
    Probe* p = (Probe*)__nw__8igObjectFUlP12igMemoryPool(0x5C, 0);
    if (p) {
        __ct__8igObjectFv(p);
        p->vtable = __vt__13igNamedObject;
        p->name._p = 0;
        p->vtable = lbl_80219D14;
        p->_0C.p = 0;
        p->_10.p = 0;
        p->vtable = lbl_80218990;
        p->_1C.p = 0;
        p->vtable = lbl_80216F78;
        p->_20.p = 0;
        p->_24.p = 0;
        p->_28.p = 0;
        p->_2C.p = 0;
        p->_30.p = 0;
        p->_38.p = 0;
        p->_3C.p = 0;
        p->_40.p = 0;
        p->_44.p = 0;
        p->_48.p = 0;
        p->_54.p = 0;
        p->_58.p = 0;
    }
    void* result = *(void**)((igU8*)p + lbl_802329D0->_390);
    fn_80106B48(p, 1);
    return result;
}

extern "C" void* fn_80106B48(Probe* p, igS32 flag) {
    igS16 keep = (igS16)flag;
    if (p) {
        p->vtable = lbl_80216F78;
        p->_58.~IgRef();
        p->_54.~IgRef();
        p->_48.~IgRef();
        p->_44.~IgRef();
        p->_40.~IgRef();
        p->_3C.~IgRef();
        p->_38.~IgRef();
        p->_30.~IgRef();
        p->_2C.~IgRef();
        p->_28.~IgRef();
        p->_24.~IgRef();
        p->_20.~IgRef();
        if (p) {
            p->vtable = lbl_80218990;
            p->_1C.~IgRef();
            if (p) {
                p->vtable = lbl_80219D14;
                p->_10.~IgRef();
                p->_0C.~IgRef();
                if (p) {
                    p->vtable = __vt__13igNamedObject;
                    p->name.~igStringRef();
                }
            }
        }
        if (keep > 0)
            __dl__8igObjectFPv(p);
    }
    return p;
}
