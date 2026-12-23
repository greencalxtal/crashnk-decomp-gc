// REL unit .text 0x1ED3AC..0x1ED6EC: fn_1_1ED3AC, meta field registration,
// and fn_1_1ED568, create-read-delete of the 0x30-byte 2d scene info.
#include "rel/vv_scene.h"

extern "C" {
extern u32 lbl_802408D8;
extern char lbl_1_data_2B350[];
void fn_1_E956C();
void fn_1_11974();
void fn_80007024(void* dst, void (*ctor)(), void (*dtor)(), int size, int n);
void fn_80006FAC(void* dst, void (*dtor)(), int size, int n);
}

static inline void* loadSlot(void** slot) { return *slot; }

#pragma opt_propagation off
extern "C" void fn_1_1ED3AC() {
    u8* pool = (u8*)&lbl_1_bss_58968;
    void* m = loadSlot((void**)(pool + 0x620));
    char* str = lbl_1_data_2A5F0;
    s32 idx = ((s32 (*)(void*))fn_80056B18)(m);
    fn_800566BC(m, str + 0x73C, 6);
    SceneField* f = (SceneField*)fn_80056674(m, idx);
    f->f38 = sceneTexType((u32*)(pool + 0x5CC));
    f->f34 = 1;
    f->f26 = 0;
    f = (SceneField*)fn_80056674(m, idx + 1);
    f->f38 = sceneTexType((u32*)(pool + 0x57C));
    f->f34 = 1;
    f->f26 = 0;
    f = (SceneField*)fn_80056674(m, idx + 2);
    f->f38 = sceneTexType(&lbl_802408D8);
    f->f34 = 1;
    f = (SceneField*)fn_80056674(m, idx + 3);
    f->f38 = sceneTexType(&lbl_802408D8);
    *(s32*)((u8*)f + 0x40) = 4;
    f->f34 = 1;
    fn_80056738(m, str + 0x790, str + 0x7A8, str + 0x7C0, idx);
}
#pragma opt_propagation reset

struct Info2dObj : SceneObj {
    RefT r18;
    u8 arr1C[0x10];
    u8 pad2C[4];
    Info2dObj() {
        vt = (void**)lbl_1_data_2B350;
        r18.p = 0;
        fn_80007024(arr1C, fn_1_E956C, fn_1_11974, 4, 4);
    }
    ~Info2dObj() {
        vt = (void**)lbl_1_data_2B350;
        fn_80006FAC(arr1C, fn_1_11974, 4, 4);
    }
};

extern "C" u32 fn_1_1ED568() {
    Info2dObj* obj = new Info2dObj;
    u32 value = *(u32*)((u8*)obj + lbl_802329D0->off);
    delete obj;
    return value;
}
