// main_rel unit .text 0x222484-0x2226C4
#include "rel/vv_flare.h"

struct Obj {
    void** vt;      // 0x00
    u32 rc;         // 0x04
    u32 f08, f0C, f10;
    u8 pad14[8];
    u32 f1C, f20;
    u8 pad24[4];
    u32 f28;
    u8 pad2C[0x30];
    u32 f5C;
    u8 pad60[8];
    u32 f68;
    u8 pad6C[0xC];
    u32 f78;
    u8 pad7C[4];
    u32 arr[4];     // 0x80
    u8 pad90[0x10];
    RefT rA0, rA4, rA8;
};

extern "C" {
extern void* lbl_1_data_1E2F8[];
extern void* lbl_80219D14[];
extern void* lbl_80218990[];
extern void* lbl_802155B8[];
extern void* lbl_80218628[];
extern void* lbl_1_data_32454[];
extern void* lbl_1_data_326E0[];
extern void* lbl_1_data_32788[];
void fn_1_222068();
void fn_1_2220DC();
void* fn_1_221FEC(Obj* self, short flags);
void* fn_1_2224E8(Obj* self, short flags);
Obj* fn_1_2225DC(Obj* o);
}

extern "C" u32 fn_1_222484() {
    Obj* o = (Obj*)__nw__8igObjectFUlP12igMemoryPool(0xAC, 0);
    if (o) o = fn_1_2225DC(o);
    u32 r = U32_AT(o, lbl_802329D0->off);
    fn_1_2224E8(o, 1);
    return r;
}

extern "C" void* fn_1_2224E8(Obj* self, short flags) {
    if (self) {
        self->vt = lbl_1_data_32788;
        releaseMember(&self->rA8);
        releaseMember(&self->rA4);
        releaseMember(&self->rA0);
        fn_1_221FEC(self, 0);
        if (flags > 0) __dl__8igObjectFPv(self);
    }
    return self;
}

extern "C" Obj* fn_1_2225DC(Obj* o) {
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
    o->vt = lbl_1_data_32454;
    o->f5C = 0;
    o->f68 = 0;
    o->f78 = 0;
    o->vt = lbl_1_data_326E0;
    fn_80007024(o->arr, (void*)fn_1_2220DC, (void*)fn_1_222068, 4, 4);
    o->vt = lbl_1_data_32788;
    o->rA0.p = 0;
    o->rA4.p = 0;
    o->rA8.p = 0;
    return o;
}
