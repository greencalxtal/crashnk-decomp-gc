// main_rel unit .text 0x21A0C8-0x21A398
// Meta field setup and instantiate.
#include "rel/vv_sortable.h"

extern "C" {
extern void* lbl_1_bss_5D94C;
extern u32 lbl_80239688;
}

extern "C" void fn_1_21A0C8() {
    char* str = lbl_1_data_30AB8;
    void* m = lbl_1_bss_5D94C;
    s32 idx = fn_80056B18(m, str);
    fn_800566BC(m, str + 0x2CC, 2);
    u8* f = fn_80056674(m, idx);
    if (lbl_80239688 == 0) lbl_80239688 = fn_800575B0(lbl_802329D0->f34);
    *(u32*)(f + 0x38) = lbl_80239688;
    fn_80056738(m, str + 0x2F0, str + 0x2F8, str + 0x300, idx);
}

extern "C" {
extern void* lbl_1_data_30E54[];
extern void* lbl_1_data_30DCC[];
}

struct Cls21A188Base : ChainC<StrDeep> {
    u32 pad20, pad24, pad28, pad2C, pad30, pad34, pad38;
    RefT r3C;
    Cls21A188Base() {
        vt = lbl_1_data_30E54;
        r3C.p = 0;
    }
    ~Cls21A188Base() { vt = lbl_1_data_30E54; }
};
struct Cls21A188 : Cls21A188Base {
    Cls21A188() { vt = lbl_1_data_30DCC; }
    ~Cls21A188() { vt = lbl_1_data_30DCC; }
};

INSTANTIATE(fn_1_21A188, Cls21A188)
