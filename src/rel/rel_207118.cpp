// REL unit .text 0x207118..0x207294: builds a temporary object to read one of
// its default words (the member offset held by the global object at +0x390).
#include "rel/vv_weld.h"

extern "C" {
extern char lbl_1_data_2C814[];
extern char lbl_1_data_2E024[];
}

struct WeldSpriteBase : WeldNode {
    WeldSpriteBase() { vt = (void**)lbl_1_data_2C814; }
    ~WeldSpriteBase() { vt = (void**)lbl_1_data_2C814; }
};

struct WeldSprite : WeldSpriteBase {
    u8 pad14[0x44 - 0x14];
    WeldSprite() { vt = (void**)lbl_1_data_2E024; }
    ~WeldSprite() { vt = (void**)lbl_1_data_2E024; }
};

extern "C" u32 fn_1_207118() {
    WeldSprite* obj = new WeldSprite;
    u32 value = *(u32*)((u8*)obj + lbl_802329D0->off);
    delete obj;
    return value;
}
