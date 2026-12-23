#ifndef REL_VV_SORTABLE_H
#define REL_VV_SORTABLE_H

// Shared shapes of the classes in REL .text 0x218FCC..0x21A398. Names are
// placeholders: only offsets, vtable addresses and call targets are verified.

#include "rel/vv_particle.h"

extern "C" {
Rt* fn_1_19FE2C(void* h);
void fn_8006BD54(void* p, void* chunk);
void fn_8003A1D4(void* field, float value);
extern void* lbl_1_data_1E2F8[];
extern void* lbl_80219D14[];
extern void* lbl_80218990[];
extern char lbl_1_data_30AB8[];
}

// String handle: the pointer is 8 bytes past a header {data, refcount}.
struct StrDeep {
    char* p;
    static void operator delete(void* p) { __dl__8igObjectFPv(p); }
    ~StrDeep() {
        if (p) {
            Rt* h = fn_1_19FE2C(this);
            u32 n = h->rc - 1;
            h->rc = n;
            if (n == 0) fn_8006BD54(h->vt, h);
        }
    }
};
struct StrFlat {
    char* p;
    static void operator delete(void* p) { __dl__8igObjectFPv(p); }
    ~StrFlat() {
        if (p) {
            Rt* h = (Rt*)(p - 8);
            u32 n = h->rc - 1;
            h->rc = n;
            if (n == 0) fn_8006BD54(h->vt, h);
        }
    }
};

template <class S>
struct ChainA : ObjBase {
    S s;    // 0x08
    ChainA() {
        vt = lbl_1_data_1E2F8;
        s.p = 0;
    }
    ~ChainA() { vt = lbl_1_data_1E2F8; }
};
template <class S>
struct ChainB : ChainA<S> {
    RefT r1, r2;    // 0x0C 0x10
    ChainB() {
        this->vt = lbl_80219D14;
        r1.p = 0;
        r2.p = 0;
    }
    ~ChainB() { this->vt = lbl_80219D14; }
};
template <class S>
struct ChainC : ChainB<S> {
    u32 pad14, pad18;
    RefT r3;    // 0x1C
    ChainC() {
        this->vt = lbl_80218990;
        r3.p = 0;
    }
    ~ChainC() { this->vt = lbl_80218990; }
};

// Allocate, construct, read the member at the global offset, destroy.
#define INSTANTIATE(name, T)                                \
    extern "C" s32 name() {                                 \
        T* p = new T;                                       \
        s32 r = *(s32*)((char*)p + lbl_802329D0->off);      \
        delete p;                                           \
        return r;                                           \
    }

// First use of the meta registry in these TUs: a static local with a guard.
struct Pool5D580 {
    u8 pad0[0x361];
    u8 flag;    // 0x361
    s8 guard;   // 0x362
    u8 pad363[0x378 - 0x363];
    Rt* sortNode;             // 0x378
    u8 pad37C[0x38C - 0x37C];
    Rt* dynamicProjection;    // 0x38C
    u8 pad390[0x3A8 - 0x390];
    Rt* slots[16];    // 0x3A8
};
extern "C" Pool5D580 lbl_1_bss_5D580;
static inline void metaOnce(Pool5D580* b) {
    if (b->guard == 0) {
        b->flag = 0;
        b->guard = 1;
    }
    if (b->flag == 0) b->flag = 1;
}

#endif
