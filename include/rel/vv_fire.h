#ifndef REL_VV_FIRE_H
#define REL_VV_FIRE_H

// Shared declarations of the VV fire classes (REL .text 0x1F38AC..0x1F49C4).
// Names are placeholders: only offsets, slots and call targets are verified
// from the retail code.

// Engine calls and globals (lbl_802329D0, fn_80056738, ...) are declared once,
// in vv_particle.h. The fire units call fn_80056B18 with r4 stale.
#ifndef VV_FIND_ONE_ARG
#define VV_FIND_ONE_ARG
#endif
#include "rel/vv_particle.h"

typedef unsigned short u16;

// Reference counted meta object: count at +4, low 23 bits.
struct FRt {
    void** vt;
    u32 rc;
    void addRef() { rc++; }
    void release() {
        rc--;
        if ((rc & 0x7FFFFF) == 0) fn_800590E4(this);
    }
};

extern "C" {
void fn_80058D54(FRt**);
u32 fn_1_17D784();
}

// fn_80057240 as the fire units call it: the returned Ref goes through the
// hidden result pointer in r3.
typedef void (*FireRegisterFn)(FRt** out, int abstractFlag, void* slot, void* parent, void* hook,
                               void* getMeta, const char* name, u32 size, void* create, void* unused,
                               void* init, void* unused2, void* fields);
static inline FireRegisterFn fireRegisterFn() { return (FireRegisterFn)fn_80057240; }
static inline void fn_80057240(FRt** out, int abstractFlag, void* slot, void* parent, void* hook,
                               void* getMeta, const char* name, u32 size, void* create, void* unused,
                               void* init, void* unused2, void* fields) {
    fireRegisterFn()(out, abstractFlag, slot, parent, hook, getMeta, name, size, create, unused, init,
                     unused2, fields);
}

// Class registry block (retail lbl_1_bss_59828, accessed as one object).
struct FireBss {
    u8 pad0[0x16D];
    u8 flag;       // 0x16D
    s8 guard;      // 0x16E
    u8 pad16F[0x18C - 0x16F];
    u32 slot18C;  // 0x18C (retail lbl_1_bss_599B4)
    u32 slot190;  // 0x190 (retail lbl_1_bss_599B8)
    u8 pad194[0x1C8 - 0x194];
    u32 slot1C8;  // 0x1C8 (retail lbl_1_bss_599F0)
    u8 pad1CC[0x1F4 - 0x1CC];
    FRt* comet;    // 0x1F4 (retail lbl_1_bss_59A1C)
    u8 pad1F8[0x21C - 0x1F8];
    FRt* work;     // 0x21C (retail lbl_1_bss_59A44)
};
extern "C" FireBss lbl_1_bss_59828;

// Meta field description (fn_80056674 result): texture type slot and flag.
struct FField {
    u8 pad0[0x14];
    u16 f14;
    u8 pad16[0x38 - 0x16];
    u32 f38;
    u8 f3C;
};

static inline void fireOnce(FireBss* b) {
    if (b->guard == 0) {
        b->flag = 0;
        b->guard = 1;
    }
    if (b->flag == 0) b->flag = 1;
}

#define FIRE_META_RETURN(v, out)       \
    v[1] = v[0];                       \
    if (v[1]) v[1]->addRef();          \
    if (v[0]) {                        \
        v[0]->rc--;                    \
        if ((v[0]->rc & 0x7FFFFF) == 0) fn_800590E4(v[0]); \
    }                                  \
    *out = v[1];                       \
    if (*out) (*out)->addRef();        \
    if (v[1]) v[1]->release();

#endif
