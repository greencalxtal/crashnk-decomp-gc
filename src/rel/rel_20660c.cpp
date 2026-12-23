// REL unit .text 0x20660C..0x206794: builds a temporary object to read one of
// its default words (the member offset held by the global object at +0x390).
#include "rel/vv_weld.h"

extern "C" char lbl_1_data_2E104[];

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

struct WeldSparks : WeldNode {
    u8 pad14[0x24 - 0x14];
    Link a;    // 0x24
    Link b;    // 0x2C
    u8 pad34[0xA8 - 0x34];
    WeldSparks() {
        vt = (void**)lbl_1_data_2E104;
        a.init();
        b.init();
    }
    ~WeldSparks() { vt = (void**)lbl_1_data_2E104; }
};

extern "C" u32 fn_1_20660C() {
    WeldSparks* obj = new WeldSparks;
    u32 value = *(u32*)((u8*)obj + lbl_802329D0->off);
    delete obj;
    return value;
}
