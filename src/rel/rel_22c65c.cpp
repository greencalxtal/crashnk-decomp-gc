// REL unit .text 0x22C65C..0x22C7BC: instantiate helper of vvLightingInfoManager.
#include "rel/vv_light.h"

extern "C" {
extern void* lbl_1_data_240CC[];
extern void* lbl_1_data_336E0[];
}

struct InfoBase : ObjBase {
    ArrHandle h8;
    InfoBase() {
        vt = lbl_1_data_1E2F8;
        h8.p = 0;
    }
    ~InfoBase() { vt = lbl_1_data_1E2F8; }
};
struct InfoMgr : InfoBase {
    u32 padC;
    InfoMgr() { vt = lbl_1_data_240CC; }
    ~InfoMgr() { vt = lbl_1_data_240CC; }
};
struct LightingMgr : InfoMgr {
    RefT r10, r14;
    u8 pad18[8];
    LightingMgr() {
        vt = lbl_1_data_336E0;
        r10.p = 0;
        r14.p = 0;
    }
    ~LightingMgr() { vt = lbl_1_data_336E0; }
};

extern "C" s32 fn_1_22C65C() {
    LightingMgr* p = new LightingMgr;
    s32 r = *(s32*)((char*)p + lbl_802329D0->off);
    delete p;
    return r;
}
