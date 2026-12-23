// main_rel unit .text 0x221930-0x221AD8
#include "rel/vv_flare.h"

struct Obj {
    void** vt;      // 0x00
    u32 rc;         // 0x04
    u32 f08, f0C, f10;
    u8 pad14[8];
    u32 f1C, f20;
    u8 pad24[4];
    u32 f28;
    u8 pad2C[0x0C];
    u32 f38;
    u8 pad3C[4];
    u32 f40, f44;
    u8 pad48[0x3C];
    RefT r84;       // 0x84
    u8 pad88[8];
    RefT r90;       // 0x90
};

extern "C" {
extern void* lbl_1_data_1E2F8[];
extern void* lbl_80219D14[];
extern void* lbl_80218990[];
extern void* lbl_802155B8[];
extern void* lbl_80218628[];
extern void* lbl_1_data_2C418[];
extern void* lbl_1_data_324F8[];
void fn_1_1F72B8(void* self, int flags);
void* fn_1_221A14(Obj* self, short flags);
}

extern "C" u32 fn_1_221930() {
    Obj* o = (Obj*)__nw__8igObjectFUlP12igMemoryPool(0x94, 0);
    if (o) {
        __ct__8igObjectFv(o);
        o->vt = lbl_1_data_1E2F8;
        o->f08 = 0;
        o->vt = lbl_80219D14;
        o->f0C = 0;
        o->f10 = 0;
        o->vt = lbl_80218990;
        o->f1C = 0;
        o->vt = lbl_802155B8;
        o->f20 = 0;
        o->vt = lbl_80218628;
        o->f28 = 0;
        o->vt = lbl_1_data_2C418;
        o->f38 = 0;
        o->f40 = 0;
        o->f44 = 0;
        o->vt = lbl_1_data_324F8;
        o->r84.p = 0;
        o->r90.p = 0;
    }
    u32 r = U32_AT(o, lbl_802329D0->off);
    fn_1_221A14(o, 1);
    return r;
}

extern "C" void* fn_1_221A14(Obj* self, short flags) {
    if (self) {
        self->vt = lbl_1_data_324F8;
        releaseMember(&self->r90);
        releaseMember(&self->r84);
        fn_1_1F72B8(self, 0);
        if (flags > 0) __dl__8igObjectFPv(self);
    }
    return self;
}
