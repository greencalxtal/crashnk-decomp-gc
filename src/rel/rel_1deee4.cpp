// REL unit .text 0x1DEEE4..0x1DF1AC: instantiate helper and destructor of the
// 0x58-byte vvAlphaController2 (vtable lbl_1_data_29024).
#pragma always_inline on
#include "rel/vv_scene.h"

extern "C" {
extern void* lbl_80219D14[];
extern void* lbl_80218990[];
extern void* lbl_1_data_29024[];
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
struct Cls29024 : SetNode {
    RefT r20;  // 0x20
    u32 pad24, pad28;
    RefT r2C, r30;  // 0x2C
    u32 pad34;
    RefT r38;  // 0x38
    u32 pad3C[7];
    Cls29024() {
        vt = lbl_1_data_29024;
        r20.p = 0;
        r2C.p = 0;
        r30.p = 0;
        r38.p = 0;
    }
    ~Cls29024();
};

extern "C" s32 fn_1_1DEEE4() {
    Cls29024* p = new Cls29024;
    s32 r = *(s32*)((char*)p + lbl_802329D0->off);
    delete p;
    return r;
}

// Retail fn_1_1DEF98: the deleting destructor, emitted out of line.
Cls29024::~Cls29024() { vt = lbl_1_data_29024; }
