// REL unit .text 0x1EA714..0x1EA808: create-read-delete of a 0x24-byte SplitInfo object.
#include "rel/vv_scene.h"

extern "C" extern char lbl_1_data_2AEF0[];

struct SplitInfoObj : SceneMid {
    u8 padC[0x24 - 0xC];
    SplitInfoObj() { vt = (void**)lbl_1_data_2AEF0; }
    ~SplitInfoObj() { vt = (void**)lbl_1_data_2AEF0; }
};

extern "C" u32 fn_1_1EA714() {
    SplitInfoObj* obj = new SplitInfoObj;
    u32 value = *(u32*)((u8*)obj + lbl_802329D0->off);
    delete obj;
    return value;
}
