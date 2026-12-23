// main_rel unit .text 0x219DD0-0x219EF8
// Instantiate.
#include "rel/vv_sortable.h"

extern "C" {
extern void* lbl_801FEB08[];
extern void* lbl_1_data_2A2D0[];
extern void* lbl_80203488[];
extern void* lbl_1_data_31288[];
}

struct Cls219DD0A : ObjBase {
    Cls219DD0A() { vt = lbl_801FEB08; }
};
struct Cls219DD0B : Cls219DD0A {
    Cls219DD0B() { vt = lbl_1_data_2A2D0; }
};
struct Cls219DD0C : Cls219DD0B {
    u32 pad8;
    RefT rC;
    Cls219DD0C() {
        vt = lbl_80203488;
        rC.p = 0;
    }
    ~Cls219DD0C() { vt = lbl_80203488; }
};
struct Cls219DD0 : Cls219DD0C {
    u32 pad10, pad14;
    RefT r18;
    Cls219DD0() {
        vt = lbl_1_data_31288;
        r18.p = 0;
    }
    ~Cls219DD0() { vt = lbl_1_data_31288; }
};

INSTANTIATE(fn_1_219DD0, Cls219DD0)
