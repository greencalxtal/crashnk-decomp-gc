#ifndef REL_VV_LIGHT_SET_H
#define REL_VV_LIGHT_SET_H

// Class chain of the two light state set instantiate helpers.
#include "rel/vv_light.h"

extern "C" {
extern void* lbl_80219D14[];
extern void* lbl_80218990[];
extern void* lbl_80218FC0[];
}

struct SetBase : ObjBase {
    ArrHandleOut h8;
    SetBase() {
        vt = lbl_1_data_1E2F8;
        h8.p = 0;
    }
    ~SetBase() { vt = lbl_1_data_1E2F8; }
};
struct SetList : SetBase {
    RefT rC, r10;
    u32 pad14, pad18;
    SetList() {
        vt = lbl_80219D14;
        rC.p = 0;
        r10.p = 0;
    }
    ~SetList() { vt = lbl_80219D14; }
};
struct SetNode : SetList {
    RefT r1C;
    SetNode() {
        vt = lbl_80218990;
        r1C.p = 0;
    }
    ~SetNode() { vt = lbl_80218990; }
};
struct SetGroup : SetNode {
    RefT r20;
    SetGroup() {
        vt = lbl_80218FC0;
        r20.p = 0;
    }
    ~SetGroup() { vt = lbl_80218FC0; }
};

#endif
