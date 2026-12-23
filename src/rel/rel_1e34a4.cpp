// main_rel unit .text 0x1E34A4-0x1E35D8

#include "rel/vv_scene.h"

extern "C" {
extern void* lbl_1_bss_558F4;
extern char lbl_1_data_292E0[];
extern u32 lbl_8023EBE8;
extern u32 lbl_802396C8;
void fn_80045A94(void* field, s32 value);
void fn_8001F2FC(void* field, s32 value);
}

static inline void* loadSlot(void** slot) { return *slot; }

#pragma opt_propagation off
extern "C" void fn_1_1E34A4() {
    void* m = loadSlot(&lbl_1_bss_558F4);
    char* str = lbl_1_data_292E0;
    s32 idx = ((s32 (*)(void*))fn_80056B18)(m);
    fn_800566BC(m, str + 0x390, 4);
    fn_80045A94(fn_80056674(m, idx), -1);
    fn_8001F2FC(fn_80056674(m, idx + 1), 1);
    SceneField* f = (SceneField*)fn_80056674(m, idx + 2);
    f->f38 = sceneTexType(&lbl_8023EBE8);
    f = (SceneField*)fn_80056674(m, idx + 3);
    f->f38 = sceneTexType(&lbl_802396C8);
    fn_80056738(m, str + 0x3D0, str + 0x3E0, str + 0x3F0, idx);
}
#pragma opt_propagation reset
