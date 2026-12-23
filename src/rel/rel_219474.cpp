// main_rel unit .text 0x219474-0x219690
// Instantiate.
#include "rel/vv_sortable.h"

extern "C" {
extern void* lbl_1_data_30FD8[];
extern const float lbl_1_rodata_17840;
}

struct Cls219474 : ChainC<StrFlat> {
    RefT r20;
    float f24, f28, f2C;
    u32 pad30;
    float f34;
    Cls219474() {
        vt = lbl_1_data_30FD8;
        r20.p = 0;
        if (r20.p) r20.p->rc++;    // dead test, present in retail
        f24 = f28 = f2C = f34 = lbl_1_rodata_17840;
    }
    ~Cls219474() { vt = lbl_1_data_30FD8; }
};

INSTANTIATE(fn_1_219474, Cls219474)
