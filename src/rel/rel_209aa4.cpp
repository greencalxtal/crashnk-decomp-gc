// REL unit: creates the 0x44-byte class, reads the context slot at +0x390
// through it and destroys the temporary.
#include "rel/vv_scene.h"

extern "C" {
extern char lbl_1_data_24230[];
extern char lbl_1_data_2E3C8[];
}

struct Base_209aa4 : ObjBase {
    RefT r8;
    u8 pad0C[0x28 - 0xC];
    RefT r28;
    Base_209aa4() {
        vt = (void**)lbl_1_data_24230;
        r8.p = 0;
        r28.p = 0;
    }
    ~Base_209aa4() { vt = (void**)lbl_1_data_24230; }
};

struct Obj_209aa4 : Base_209aa4 {
    RefT r2C;
    u8 pad30[8];
    RefT r38, r3C;
    u8 pad40[4];
    Obj_209aa4() {
        vt = (void**)lbl_1_data_2E3C8;
        r2C.p = 0;
        r38.p = 0;
        r3C.p = 0;
    }
    ~Obj_209aa4() { vt = (void**)lbl_1_data_2E3C8; }
};

extern "C" u32 fn_1_209AA4() {
    Obj_209aa4* obj = new Obj_209aa4;
    u32 value = *(u32*)((u8*)obj + lbl_802329D0->off);
    delete obj;
    return value;
}
