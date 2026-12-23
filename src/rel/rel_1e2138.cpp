// REL unit .text 0x1E2138..0x1E2318: create-read-delete of a 0x54-byte class.
#include "rel/vv_reg_55528.h"

extern "C" {
extern char lbl_1_data_24230[];
extern char lbl_1_data_29B44[];
}

struct Obj1E2138Base : ObjBase {
    RefT r8;
    u8 padC[0x1C];
    RefT r28;
    Obj1E2138Base() {
        vt = (void**)lbl_1_data_24230;
        r8.p = 0;
        r28.p = 0;
    }
    ~Obj1E2138Base() { vt = (void**)lbl_1_data_24230; }
};
struct Obj1E2138 : Obj1E2138Base {
    u8 pad2C[4];
    RefT r30;
    u8 pad34[8];
    RefT r3C, r40, r44;
    u8 pad48[0x54 - 0x48];
    Obj1E2138() {
        vt = (void**)lbl_1_data_29B44;
        r30.p = 0;
        r3C.p = 0;
        r40.p = 0;
        r44.p = 0;
    }
    ~Obj1E2138() { vt = (void**)lbl_1_data_29B44; }
};

extern "C" u32 fn_1_1E2138() {
    Obj1E2138* obj = new Obj1E2138;
    u32 value = *(u32*)((u8*)obj + lbl_802329D0->off);
    delete obj;
    return value;
}
