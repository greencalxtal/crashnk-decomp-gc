// REL unit .text 0x1F295C..0x1F2A4C: create function of vvParticleAttr
// (vtable lbl_1_data_2BD94, size 0x30). Names are local placeholders.
#include "rel/vv_fx_obj.h"

extern "C" {
extern void* lbl_801FEB08[];
extern void* lbl_1_data_2A2D0[];
extern void* lbl_802021F8[];
extern void* lbl_1_data_2BD94[];
}

struct Base0 : ObjBase {
    Base0() { vt = lbl_801FEB08; }
};
struct Base1 : Base0 {
    Base1() { vt = lbl_1_data_2A2D0; }
};
struct Base2 : Base1 {
    u32 pad8[2];
    RefT r;  // 0x10
    Base2() {
        vt = lbl_802021F8;
        r.p = 0;
    }
    ~Base2() { vt = lbl_802021F8; }
};
struct ParticleAttr : Base2 {
    u32 pad14[7];
    ParticleAttr() { vt = lbl_1_data_2BD94; }
    ~ParticleAttr() { vt = lbl_1_data_2BD94; }
};

VV_CREATE(fn_1_1F295C, ParticleAttr)
