// REL unit: meta field registration of vvEnvMapShader.
#define VV_FIND_ONE_ARG
#include "rel/vv_scene.h"

extern "C" {
extern void* lbl_1_bss_5C9F4;
extern char lbl_1_data_2E600[];
extern u32 lbl_80239688;
extern u32 lbl_1_bss_5CA2C;
extern u32 lbl_802396C8;
void fn_1_20ABB4();
void fn_1_20AC20();
void fn_80056B24(void* fn);
}

static inline void* regSlot(void** slot) { return *slot; }

#pragma opt_propagation off
extern "C" void fn_1_X0020AA2C() {
    void* m = regSlot(&lbl_1_bss_5C9F4);
    char* str = lbl_1_data_2E600;
    s32 idx = fn_80056B18(m);
    fn_800566BC(m, str + 0x38, 3);
    SceneField* f;
    f = (SceneField*)fn_80056674(m, idx);
    f->f38 = sceneTexType(&lbl_80239688);
    f = (SceneField*)fn_80056674(m, idx + 1);
    f->f38 = sceneTexType(&lbl_1_bss_5CA2C);
    f = (SceneField*)fn_80056674(m, idx + 2);
    f->f38 = sceneTexType(&lbl_802396C8);
    f->f26 = 0;
    fn_80056738(m, str + 0x7C, str + 0x88, str + 0x94, idx);
    *(void**)((u8*)lbl_1_bss_5C9F4 + 0x3C) = (void*)fn_1_20ABB4;
    fn_80056B24((void*)fn_1_20AC20);
}
