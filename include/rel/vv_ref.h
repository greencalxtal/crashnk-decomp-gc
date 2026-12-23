#ifndef REL_VV_REF_H
#define REL_VV_REF_H

// Counted references of the VV effect classes (REL .text 0x21F6EC..0x220724).
// Names are placeholders: only offsets, slots and call targets are verified.

#include "rel/vv_fire.h"

struct VRef {
    FRt* p;
    VRef() {}
    VRef(FRt* x) : p(x) {}  // adopts a reference the callee already took
    VRef(const VRef& o) : p(o.p) { if (p) p->addRef(); }
    ~VRef() { if (p) p->release(); }
};

// Reference list: count at +8, array at +0x10.
struct VList {
    u8 pad0[8];
    s32 count;   // 0x08
    u8 padC[4];
    FRt** data;  // 0x10

    void clear() {
        s32 n = count;
        for (s32 i = 0; i < n; i++) {
            if (data[i]) data[i]->release();
        }
        s32 m = count;
        for (s32 j = 0; j < m; j++) data[j] = 0;
        count = 0;
    }
};

#endif
