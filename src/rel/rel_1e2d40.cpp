// REL unit .text 0x1E2D40..0x1E2F08: create-read-delete of a 0x30-byte class.
#include "rel/vv_reg_55528.h"

extern "C" {
extern char lbl_1_data_297D0[];
extern char lbl_1_data_29780[];
extern char lbl_1_data_29730[];
}

struct Obj1E2D40Root : ObjBase {
    RefT r8, rC, r10;
    Obj1E2D40Root() {
        vt = (void**)lbl_1_data_297D0;
        r8.p = 0;
        rC.p = 0;
        r10.p = 0;
    }
    ~Obj1E2D40Root() { vt = (void**)lbl_1_data_297D0; }
};
struct Obj1E2D40Mid : Obj1E2D40Root {
    u8 pad14[0x14];
    RefT r28, r2C;
    Obj1E2D40Mid() {
        vt = (void**)lbl_1_data_29780;
        r28.p = 0;
        r2C.p = 0;
    }
    ~Obj1E2D40Mid() { vt = (void**)lbl_1_data_29780; }
};
struct Obj1E2D40 : Obj1E2D40Mid {
    Obj1E2D40() { vt = (void**)lbl_1_data_29730; }
    ~Obj1E2D40() { vt = (void**)lbl_1_data_29730; }
};

extern "C" u32 fn_1_1E2D40() {
    Obj1E2D40* obj = new Obj1E2D40;
    u32 value = *(u32*)((u8*)obj + lbl_802329D0->off);
    delete obj;
    return value;
}
