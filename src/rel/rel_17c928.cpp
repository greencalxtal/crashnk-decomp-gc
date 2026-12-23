// REL unit .text 0x17C928..0x17CBF0: vvInstancedNode instantiate and its deleting destructor.
#include "rel/vv_particle.h"

extern "C" {
void fn_8006BD54(void* p, void* chunk);
void* fn_1_17C9DC(void* self, short flags);
extern void* lbl_1_data_1E2F8[];
extern void* lbl_80219D14[];
extern void* lbl_80218990[];
extern void* lbl_1_data_200C8[];
}

// String handle: the pointer is 8 bytes past a header {data, refcount}.
struct StrFlat {
    char* p;
    ~StrFlat() {
        if (p) {
            Rt* h = (Rt*)(p - 8);
            u32 n = h->rc - 1;
            h->rc = n;
            if (n == 0) fn_8006BD54(h->vt, h);
        }
    }
};

struct ChainA : ObjBase {
    StrFlat s8;
    ChainA() {
        vt = lbl_1_data_1E2F8;
        s8.p = 0;
    }
    ~ChainA() { vt = lbl_1_data_1E2F8; }
};
struct ChainB : ChainA {
    RefT rC, r10;
    ChainB() {
        vt = lbl_80219D14;
        rC.p = 0;
        r10.p = 0;
    }
    ~ChainB() { vt = lbl_80219D14; }
};
struct ChainC : ChainB {
    u32 pad14, pad18;
    RefT r1C;
    ChainC() {
        vt = lbl_80218990;
        r1C.p = 0;
    }
    ~ChainC() { vt = lbl_80218990; }
};
struct InstancedNode : ChainC {
    RefT r20;
    StrFlat s24;
    u32 pad28;
    RefT r2C, r30;
    InstancedNode() {
        vt = lbl_1_data_200C8;
        r20.p = 0;
        s24.p = 0;
        r2C.p = 0;
        r30.p = 0;
    }
    ~InstancedNode() { vt = lbl_1_data_200C8; }
};

extern "C" s32 fn_1_17C928() {
    InstancedNode* p = new InstancedNode;
    s32 r = *(s32*)((char*)p + lbl_802329D0->off);
    fn_1_17C9DC(p, 1);
    return r;
}

#pragma always_inline on
extern "C" void* fn_1_17C9DC(void* self, short flags) {
    if (self) {
        ((InstancedNode*)self)->~InstancedNode();
        if (flags > 0) __dl__8igObjectFPv(self);
    }
    return self;
}
