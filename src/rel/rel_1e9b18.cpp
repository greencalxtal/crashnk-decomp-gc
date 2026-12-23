// REL unit .text 0x1E9B18..0x1E9C8C: SplitRegister field setup.
#define VV_FIND_ONE_ARG
#include "rel/vv_scene.h"

extern "C" {
extern void* lbl_1_bss_58E70;
extern u32 lbl_1_bss_58E94;
extern u32 lbl_1_bss_58F1C;
extern u32 lbl_1_bss_58F88;
}

static inline void* loadSlot(void** slot) { return *slot; }

#pragma opt_propagation off
extern "C" void fn_1_1E9B18() {
    void* meta = loadSlot(&lbl_1_bss_58E70);
    char* d = lbl_1_data_2A5F0;
    s32 base = fn_80056B18(meta);
    fn_800566BC(meta, d + 0x20, 3);
    SceneField* f;
    f = (SceneField*)fn_80056674(meta, base);
    f->f38 = sceneTexType(&lbl_1_bss_58E94);
    f->f34 = 1;
    f = (SceneField*)fn_80056674(meta, base + 1);
    f->f38 = sceneTexType(&lbl_1_bss_58F1C);
    f->f34 = 1;
    f = (SceneField*)fn_80056674(meta, base + 2);
    f->f38 = sceneTexType(&lbl_1_bss_58F88);
    f->f34 = 1;
    fn_80056738(meta, d + 0x6C, d + 0x78, d + 0x84, base);
}
