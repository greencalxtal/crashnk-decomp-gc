// REL unit .text 0x1DAC78..0x1DAEAC (VV rendering: class instantiate and its
// destructor). See include/rel/vv_smoke_ref.h.
#include "rel/vv_smoke_ref.h"

extern void* lbl_80218990[];
extern void* lbl_1_data_28378[];
extern void* lbl_8021CF58[];
extern void* lbl_1_data_282DC[];

struct Cls68C : ChainB<StrDeep> {
    u32 pad14, pad18;
    RefT r1C;
    Cls68C() {
        vt = lbl_80218990;
        r1C.p = 0;
    }
    ~Cls68C() { vt = lbl_80218990; }
};
struct Cls68D : Cls68C {
    Cls68D() { vt = lbl_1_data_28378; }
    ~Cls68D() { vt = lbl_1_data_28378; }
};
struct Cls68E : Cls68D {
    Cls68E() { vt = lbl_8021CF58; }
    ~Cls68E() { vt = lbl_8021CF58; }
};
struct Cls68 : Cls68E {
    u8 pad20[0x48];
    Cls68() { vt = lbl_1_data_282DC; }
    ~Cls68() { vt = lbl_1_data_282DC; }
};

extern "C" {
Cls68* fn_1_1DAD34(Cls68* self, s16 flags);

s32 fn_1_1DAC78() {
    Cls68* p = new Cls68;
    s32 r = *(s32*)((char*)p + lbl_802329D0->off);
    fn_1_1DAD34(p, 1);
    return r;
}

Cls68* fn_1_1DAD34(Cls68* self, s16 flags) {
    if (self) {
        self->~Cls68();
        if (flags > 0) __dl__8igObjectFPv(self);
    }
    return self;
}
}
