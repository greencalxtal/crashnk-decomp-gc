// REL unit .text 0x203204..0x2033C4: builds a temporary vvSmokeGenSimple2 to
// read one of its default words (the member offset held by the global object
// at +0x390). Class layout names are placeholders.
#include "rel/vv_smoke.h"

extern "C" {
extern char lbl_80219D14[];
extern char lbl_1_data_2DBF0[];
}

struct SmokeNode : SceneBase {
    RefT r0C;
    RefT r10;
    SmokeNode() {
        vt = (void**)lbl_80219D14;
        r0C.p = 0;
        r10.p = 0;
    }
    ~SmokeNode() { vt = (void**)lbl_80219D14; }
};

// Empty circular list.
struct Link {
    Link* next;
    Link* prev;
    void init() {
        next = 0;
        prev = 0;
        next = this;
        prev = this;
    }
};

struct SmokeGen : SmokeNode {
    u8 pad14[0x38 - 0x14];
    Link a;    // 0x38
    Link b;    // 0x40
    u8 pad48[0x104 - 0x48];
    RefT r104;
    u8 pad108[0x118 - 0x108];
    SmokeGen() {
        vt = (void**)lbl_1_data_2DBF0;
        a.init();
        b.init();
        r104.p = 0;
    }
    ~SmokeGen() { vt = (void**)lbl_1_data_2DBF0; }
};

extern "C" u32 fn_1_203204() {
    SmokeGen* obj = new SmokeGen;
    u32 value = *(u32*)((u8*)obj + lbl_802329D0->off);
    delete obj;
    return value;
}
