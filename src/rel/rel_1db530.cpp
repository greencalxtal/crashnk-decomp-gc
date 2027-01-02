// REL unit .text 0x1DB530..0x1DB70C (VV rendering: vvCarSmoke instantiate).
// See include/rel/vv_smoke_ref.h.
#include "rel/vv_smoke_ref.h"

extern void* lbl_1_data_2DBF0[];
extern void* lbl_1_data_285C0[];

struct ListHead {
    void* next;
    void* prev;
    void init() {
        next = 0;
        prev = 0;
        next = this;
        prev = this;
    }
};

struct SmokeGen : ChainB<StrFlat> {
    u8 pad14[0x24];
    ListHead list38;   // 0x38
    ListHead list40;   // 0x40
    u8 pad48[0xBC];
    RefT r104;         // 0x104
    u8 pad108[0x1C];
    SmokeGen() {
        vt = lbl_1_data_2DBF0;
        list38.init();
        list40.init();
        r104.p = 0;
    }
    ~SmokeGen() { vt = lbl_1_data_2DBF0; }
};
struct CarSmoke : SmokeGen {
    CarSmoke() { vt = lbl_1_data_285C0; }
    ~CarSmoke() { vt = lbl_1_data_285C0; }
};

extern "C" s32 fn_1_1DB530() {
    CarSmoke* p = new CarSmoke;
    s32 r = *(s32*)((char*)p + lbl_802329D0->off);
    delete p;
    return r;
}
