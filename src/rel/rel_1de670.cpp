// REL unit .text 0x1DE670..0x1DE890: instantiate helper of the 0x38-byte class
// (vtable lbl_1_data_29208): create, read the meta offset, destroy.
#include "rel/vv_scene.h"

extern "C" {
extern void* lbl_80219D14[];
extern void* lbl_80218990[];
extern void* lbl_1_data_29208[];
}

struct SetList : SceneBase {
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
struct Cls29208 : SetNode {
    u32 pad20;
    RefT r24;  // 0x24
    u32 pad28;
    RefT r2C;  // 0x2C
    u32 pad30, pad34;
    Cls29208() {
        vt = lbl_1_data_29208;
        r24.p = 0;
        r2C.p = 0;
    }
    ~Cls29208() { vt = lbl_1_data_29208; }
};

extern "C" s32 fn_1_1DE670() {
    Cls29208* p = new Cls29208;
    s32 r = *(s32*)((char*)p + lbl_802329D0->off);
    delete p;
    return r;
}
