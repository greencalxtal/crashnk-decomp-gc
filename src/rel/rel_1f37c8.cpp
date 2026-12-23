// REL unit .text 0x1F37C8..0x1F3884: create function of vvFireComet
// (vtable lbl_1_data_2BEA8, size 0x34). Names are local placeholders.
#include "rel/vv_fx_obj.h"

extern "C" void* lbl_1_data_2BEA8[];

struct FireComet : ObjBase {
    u32 pad8;
    RefT r;  // 0x0C
    u32 pad10[(0x34 - 0x10) / 4];
    FireComet() {
        vt = lbl_1_data_2BEA8;
        r.p = 0;
    }
    ~FireComet() { vt = lbl_1_data_2BEA8; }
};

VV_CREATE(fn_1_1F37C8, FireComet)
