// Engine unit .text 0x801496E4..0x80149898: temporary named probe object; returns one default-value slot (fn_801496E4).
#include "ig/ig_twins.h"

extern "C" char lbl_8021FE20[];
extern "C" char lbl_80218990[];
extern "C" char lbl_80219D14[];
extern "C" char __vt__13igNamedObject[];

static inline void releaseRef(void* p) {
    if (p) ((igObject*)p)->release();
}

struct ProbeD {
    void* vtable;        /* +0x00 */
    igU32 refCount;      /* +0x04 */
    igStringRef name;    /* +0x08 */
    igObject* ref0C;
    igObject* ref10;
    igU8 _14[8];
    igObject* ref1C;
    igU8 _20[4];
};

extern "C" void* fn_801496E4() {
    ProbeD* p = (ProbeD*)__nw__8igObjectFUlP12igMemoryPool(0x24, 0);
    if (p) {
        __ct__8igObjectFv(p);
        p->vtable = __vt__13igNamedObject;
        p->name._p = 0;
        p->vtable = lbl_80219D14;
        p->ref0C = 0;
        p->ref10 = 0;
        p->vtable = lbl_80218990;
        p->ref1C = 0;
        p->vtable = lbl_8021FE20;
    }
    void* result = *(void**)((igU8*)p + lbl_802329D0->_390);
    if (p) {
        p->vtable = lbl_8021FE20;
        p->vtable = lbl_80218990;
        releaseRef(p->ref1C);
        p->vtable = lbl_80219D14;
        releaseRef(p->ref10);
        releaseRef(p->ref0C);
        p->vtable = __vt__13igNamedObject;
        p->name.~igStringRef();
        __dl__8igObjectFPv(p);
    }
    return result;
}
