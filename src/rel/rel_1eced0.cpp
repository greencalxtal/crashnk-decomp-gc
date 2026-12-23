// REL unit .text 0x1ECED0..0x1ED1D0: fn_1_1ECED0, meta field registration,
// and fn_1_1ECFF0, create-read-delete of the 0xAC-byte 2d scene info manager.
#include "rel/vv_scene.h"

extern "C" {
extern void* lbl_1_bss_58F7C;
extern u32 lbl_80241FF8;
extern char lbl_1_data_240CC[];
extern char lbl_1_data_2B3D8[];
void fn_1_1ED1D0();
void fn_1_41664();
void fn_80007024(void* dst, void (*ctor)(), void (*dtor)(), int size, int n);
void fn_80006FAC(void* dst, void (*dtor)(), int size, int n);
void fn_800A66FC(void* p);
}

static inline void* loadSlot(void** slot) { return *slot; }

#pragma opt_propagation off
extern "C" void fn_1_1ECED0() {
    void* m = loadSlot(&lbl_1_bss_58F7C);
    char* str = lbl_1_data_2A5F0;
    s32 idx = ((s32 (*)(void*))fn_80056B18)(m);
    fn_800566BC(m, str + 0x6D4, 2);
    SceneField* f = (SceneField*)fn_80056674(m, idx);
    f->f38 = sceneTexType(&lbl_80241FF8);
    f->f34 = 1;
    f = (SceneField*)fn_80056674(m, idx + 1);
    f->f38 = sceneTexType(&lbl_80241FF8);
    f->f34 = 1;
    fn_80056738(m, str + 0x6FC, str + 0x704, str + 0x70C, idx);
}
#pragma opt_propagation reset

struct ManagerBase : SceneBase {
    ManagerBase() { vt = (void**)lbl_1_data_240CC; }
    ~ManagerBase() { vt = (void**)lbl_1_data_240CC; }
};

struct ManagerObj : ManagerBase {
    u8 padC[4];
    RefT r10;
    RefT r14;
    RefT r18;
    u8 arr1C[0x10];
    u8 m2C[0x40];
    u8 m6C[0x40];
    ManagerObj() {
        vt = (void**)lbl_1_data_2B3D8;
        r10.p = 0;
        r14.p = 0;
        r18.p = 0;
        fn_80007024(arr1C, fn_1_1ED1D0, fn_1_41664, 4, 4);
        fn_800A66FC(m2C);
        fn_800A66FC(m6C);
    }
    ~ManagerObj() {
        vt = (void**)lbl_1_data_2B3D8;
        fn_80006FAC(arr1C, fn_1_41664, 4, 4);
    }
};

extern "C" u32 fn_1_1ECFF0() {
    ManagerObj* obj = new ManagerObj;
    u32 value = *(u32*)((u8*)obj + lbl_802329D0->off);
    delete obj;
    return value;
}
