// REL unit .text 0x1E24E8..0x1E27B0: meta field registration and the create-read-delete of its 0x30-byte class.
#include "rel/vv_reg_55528.h"

extern "C" {
extern char lbl_80221670[];
extern char lbl_8021FB78[];
extern char lbl_1_data_29A88[];
extern void* lbl_1_bss_55818;
extern u32 lbl_802426B8;
extern u32 lbl_80239490;
extern u32 lbl_8023ADA8;
}

#pragma opt_propagation off
extern "C" void fn_1_1E24E8() {
    void* m = regSlot(&lbl_1_bss_55818);
    char* str = lbl_1_data_292E0;
    s32 idx = fn_80056B18(m);
    fn_800566BC(m, str + 0x1A4, 0xA);
    SceneField* f;
    f = (SceneField*)fn_80056674(m, idx);
    f->f38 = sceneTexType(&lbl_802426B8);
    f = (SceneField*)fn_80056674(m, idx + 3);
    f->f38 = sceneTexType(&lbl_80239490);
    f->f34 = 1;
    f = (SceneField*)fn_80056674(m, idx + 4);
    f->f38 = sceneTexType(&lbl_8023ADA8);
    f->f34 = 1;
    f = (SceneField*)fn_80056674(m, idx + 5);
    f->f38 = sceneTexType(&lbl_8023ADA8);
    f->f34 = 1;
    fn_80056738(m, str + 0x248, str + 0x270, str + 0x298, idx);
}

// Two base vtables are stored before the class's own; the bases are folded into
// one constructor here.
struct Obj1E26A8 : ObjBase {
    u8 pad8[0x20];
    RefT r28, r2C;
    Obj1E26A8() {
        vt = (void**)lbl_80221670;
        vt = (void**)lbl_8021FB78;
        vt = (void**)lbl_1_data_29A88;
        r28.p = 0;
        r2C.p = 0;
    }
    ~Obj1E26A8() { vt = (void**)lbl_1_data_29A88; }
};

#pragma opt_propagation on
extern "C" u32 fn_1_1E26A8() {
    Obj1E26A8* obj = new Obj1E26A8;
    u32 value = *(u32*)((u8*)obj + lbl_802329D0->off);
    delete obj;
    return value;
}
