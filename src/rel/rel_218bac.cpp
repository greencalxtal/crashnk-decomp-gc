// main_rel unit .text 0x218BAC-0x218DF4
// Instantiate vvDynamicProjection.
#pragma always_inline on
#pragma inline_depth(16)
#include "rel/vv_sortable.h"

extern "C" {
extern void* lbl_802155B8[];
extern void* lbl_1_data_311F0[];
}

struct AttrSet : ChainC<StrDeep> {
    RefT r20;    // 0x20
    AttrSet() {
        vt = lbl_802155B8;
        r20.p = 0;
    }
    ~AttrSet() { vt = lbl_802155B8; }
};

struct DynamicProjection : AttrSet {
    u8 pad24[0x34 - 0x24];
    RefT r34;    // 0x34
    DynamicProjection() {
        vt = lbl_1_data_311F0;
        r34.p = 0;
    }
    ~DynamicProjection() { vt = lbl_1_data_311F0; }
};

INSTANTIATE(fn_1_218BAC, DynamicProjection)
