// REL unit .text 0x221150..0x221494: fn_1_221150 (allocates a 0x80-byte VV object,
// sets its vtable and fields, then runs fn_1_221220 on it) and fn_1_221220 (the
// destructor chain: retargets the vtable at each base, releases the members at
// 0x78..0x0C and the handle at +0x8, deletes the object when flags > 0).
#include "rel/vv_ref.h"

struct Obj221 {
    void** vt;  // 0x00
    u32 f04;
    u32 f08;
    u32 f0C;
    u32 f10;
    u8 pad14[8];
    u32 f1C;
    u32 f20;
    u8 pad24[4];
    u32 f28;
    u8 pad2C[0x30];
    u32 f5C;
    u8 pad60[8];
    u32 f68;
    u8 pad6C[0x0C];
    u32 f78;
};

extern "C" {
void* __nw__8igObjectFUlP12igMemoryPool(u32 size, int pool);
void __ct__8igObjectFv(void* self);
void __dl__8igObjectFPv(void* p);
void* lbl_1_data_32454[];
void* lbl_1_data_1E2F8[];
void* lbl_80219D14[];
void* lbl_80218990[];
void* lbl_802155B8[];
void* lbl_80218628[];
FRt* fn_1_19FE2C(void* h);
void fn_8006BD54(void* block, void* chunk);
void* fn_1_221220(Obj221* self, s32 flags);
}

// Releases the counted member stored at base+off (a null member is skipped).
static inline void releaseAt(void* base, u32 off) {
    FRt* m = *(FRt**)((u8*)base + off);
    if (m) m->release();
}

#pragma dont_inline on
extern "C" void* fn_1_221220(Obj221* self, s32 flags) {
    if (!self) return self;
    self->vt = lbl_1_data_32454;
    releaseAt(self, 0x78);
    releaseAt(self, 0x68);
    releaseAt(self, 0x5C);
    self->vt = lbl_80218628;
    releaseAt(self, 0x28);
    self->vt = lbl_802155B8;
    releaseAt(self, 0x20);
    self->vt = lbl_80218990;
    releaseAt(self, 0x1C);
    self->vt = lbl_80219D14;
    releaseAt(self, 0x10);
    releaseAt(self, 0x0C);
    self->vt = lbl_1_data_1E2F8;
    if (self->f08) {
        FRt* h = fn_1_19FE2C((u8*)self + 8);
        h->rc = h->rc - 1;
        if (h->rc == 0) fn_8006BD54(h->vt, h);
    }
    if ((short)flags > 0) __dl__8igObjectFPv(self);
    return self;
}
#pragma dont_inline reset

extern "C" void* fn_1_221150() {
    Obj221* o = (Obj221*)__nw__8igObjectFUlP12igMemoryPool(0x80, 0);
    if (o) {
        __ct__8igObjectFv(o);
        o->f08 = 0;
        o->vt = lbl_1_data_1E2F8;
        o->f0C = 0;
        o->f10 = 0;
        o->vt = lbl_80219D14;
        o->f1C = 0;
        o->vt = lbl_80218990;
        o->f20 = 0;
        o->vt = lbl_802155B8;
        o->f28 = 0;
        o->vt = lbl_80218628;
        o->f5C = 0;
        o->f68 = 0;
        o->f78 = 0;
        o->vt = lbl_1_data_32454;
    }
    u32 off = *(u32*)((u8*)lbl_802329D0 + 0x390);
    void* res = *(void**)((u8*)o + off);
    fn_1_221220(o, 1);
    return res;
}
