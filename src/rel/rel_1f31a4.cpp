// REL unit .text 0x1F31A4..0x1F33C4: create function of vvFireWorkSystem
// (vtable lbl_1_data_2BE20, size 0x98). Names are local placeholders.
#include "rel/vv_fx_obj.h"

extern "C" {
extern void* lbl_1_data_1E2F8[];
extern void* lbl_80219D14[];
extern void* lbl_80218990[];
extern void* lbl_1_data_2BE20[];
}

struct ChainA : ObjBase {
    StrFlat s;  // 0x08
    ChainA() {
        vt = lbl_1_data_1E2F8;
        s.p = 0;
    }
    ~ChainA() { vt = lbl_1_data_1E2F8; }
};
struct ChainB : ChainA {
    RefT r1, r2;  // 0x0C
    ChainB() {
        vt = lbl_80219D14;
        r1.p = 0;
        r2.p = 0;
    }
    ~ChainB() { vt = lbl_80219D14; }
};
struct ChainC : ChainB {
    u32 pad14[2];
    RefT r3;  // 0x1C
    ChainC() {
        vt = lbl_80218990;
        r3.p = 0;
    }
    ~ChainC() { vt = lbl_80218990; }
};
struct FireWorkSystem : ChainC {
    u32 pad20[(0x74 - 0x20) / 4];
    RefT r4;  // 0x74
    u32 pad78[(0x94 - 0x78) / 4];
    RefT r5;  // 0x94
    FireWorkSystem() {
        vt = lbl_1_data_2BE20;
        r4.p = 0;
        r5.p = 0;
    }
    ~FireWorkSystem() { vt = lbl_1_data_2BE20; }
};

VV_CREATE(fn_1_1F31A4, FireWorkSystem)
