// main_rel unit .text 0x22FBFC-0x22FCD4: reads one field of a temporary
// instance (lbl_802329D0->off), then destroys it.

#include "rel/vv_particle.h"

struct Obj {
    void* vt;
    u32 rc;
    u32 f08, f0C, f10;
    u8 pad14[8];
    u32 f1C;
    u8 pad20[4];
    u32 f24, f28, f2C, f30;
};

extern "C" {
extern void* lbl_1_data_1E2F8[];
extern void* lbl_80219D14[];
extern void* lbl_80218990[];
extern void* lbl_8021B000[];
extern void* lbl_8021B600[];
extern void* lbl_1_data_33C68[];
extern void* lbl_1_data_33D18[];
void* fn_1_22FCD4(Obj* self, short flags);

u32 fn_1_22FBFC() {
    Obj* o = (Obj*)__nw__8igObjectFUlP12igMemoryPool(0x34, 0);
    if (o) {
        __ct__8igObjectFv(o);
        o->vt = lbl_1_data_1E2F8;
        o->f08 = 0;
        o->vt = lbl_80219D14;
        o->f0C = 0;
        o->f10 = 0;
        o->vt = lbl_80218990;
        o->f1C = 0;
        o->vt = lbl_8021B000;
        o->vt = lbl_8021B600;
        o->f24 = 0;
        o->f28 = 0;
        o->f2C = 0;
        o->f30 = 0;
        o->vt = lbl_1_data_33C68;
        o->vt = lbl_1_data_33D18;
    }
    u32 r = *(u32*)((u8*)o + lbl_802329D0->off);
    fn_1_22FCD4(o, 1);
    return r;
}
}
