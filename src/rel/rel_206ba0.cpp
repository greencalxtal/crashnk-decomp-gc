// REL unit .text 0x206BA0..0x206D54: builds a temporary object to read one of
// its default words (the member offset held by the global object at +0x390).
#include "rel/vv_weld.h"

extern "C" {
extern char lbl_80218990[];
extern char lbl_1_data_2E1A0[];
}

struct WeldGroup : WeldNode {
    u8 pad14[0x1C - 0x14];
    RefT r1C;    // 0x1C
    WeldGroup() {
        vt = (void**)lbl_80218990;
        r1C.p = 0;
    }
    ~WeldGroup() { vt = (void**)lbl_80218990; }
};

struct WeldSFX : WeldGroup {
    u8 pad20[0x4C - 0x20];
    WeldSFX() { vt = (void**)lbl_1_data_2E1A0; }
    ~WeldSFX() { vt = (void**)lbl_1_data_2E1A0; }
};

extern "C" u32 fn_1_206BA0() {
    WeldSFX* obj = new WeldSFX;
    u32 value = *(u32*)((u8*)obj + lbl_802329D0->off);
    delete obj;
    return value;
}
