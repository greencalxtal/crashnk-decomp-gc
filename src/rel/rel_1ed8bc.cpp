// REL unit .text 0x1ED8BC..0x1ED9E8: meta field registration of
// vv2dSceneInfo.
#include "rel/vv_scene.h"

extern "C" {
extern void* lbl_1_bss_58FA4;
void fn_80045A94(void* field, int v);
}

static inline void* loadSlot(void** slot) { return *slot; }

#pragma opt_propagation off
extern "C" void fn_1_1ED8BC() {
    void* m = loadSlot(&lbl_1_bss_58FA4);
    char* str = lbl_1_data_2A5F0;
    s32 idx = ((s32 (*)(void*))fn_80056B18)(m);
    fn_800566BC(m, str + 0x7F0, 3);
    SceneField* f = (SceneField*)fn_80056674(m, idx);
    f->f38 = sceneTexType(&lbl_80240A60);
    f = (SceneField*)fn_80056674(m, idx + 1);
    f->f38 = sceneTexType(&lbl_80240A60);
    *(s32*)((u8*)f + 0x40) = 4;
    fn_80045A94(fn_80056674(m, idx + 2), -1);
    fn_80056738(m, str + 0x820, str + 0x82C, str + 0x838, idx);
}
#pragma opt_propagation reset
