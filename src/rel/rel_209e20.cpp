// REL unit: meta field registration of vvTextElement.
#define VV_FIND_ONE_ARG
#include "rel/vv_scene.h"

extern "C" {
extern void* lbl_1_bss_5C5E4;
extern char lbl_1_data_2E230[];
extern u32 lbl_802426B8;
extern u32 lbl_80239490;
}

static inline void* regSlot(void** slot) { return *slot; }

#pragma opt_propagation off
extern "C" void fn_1_209E20() {
    void* m = regSlot(&lbl_1_bss_5C5E4);
    char* str = lbl_1_data_2E230;
    s32 idx = fn_80056B18(m);
    fn_800566BC(m, str + 0xEC, 6);
    SceneField* f;
    f = (SceneField*)fn_80056674(m, idx);
    f->f38 = sceneTexType(&lbl_802426B8);
    f = (SceneField*)fn_80056674(m, idx + 3);
    f->f38 = sceneTexType(&lbl_80239490);
    f->f34 = 1;
    f = (SceneField*)fn_80056674(m, idx + 4);
    f->f38 = sceneTexType(&lbl_80239490);
    f->f34 = 1;
    fn_80056738(m, str + 0x150, str + 0x168, str + 0x180, idx);
}
