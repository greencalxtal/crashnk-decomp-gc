// REL unit .text 0x1EB724..0x1EB848: SceneInfoManager field setup.
#include "rel/vv_scene.h"

extern "C" {
extern void* lbl_1_bss_58F1C;
extern u32 lbl_1_bss_58EE4;
extern u32 lbl_802408D8;
}

#pragma opt_propagation off
extern "C" void fn_1_1EB724() {
    void* meta = lbl_1_bss_58F1C;
    char* d = lbl_1_data_2A5F0;
    s32 base = fn_80056B18(meta, d);
    fn_800566BC(meta, d + 0x500, 2);
    SceneField* f;
    f = (SceneField*)fn_80056674(meta, base);
    f->f38 = sceneTexType(&lbl_1_bss_58EE4);
    f->f34 = 1;
    f->f26 = 0;
    f = (SceneField*)fn_80056674(meta, base + 1);
    f->f38 = sceneTexType(&lbl_802408D8);
    f->f34 = 1;
    fn_80056738(meta, d + 0x524, d + 0x52C,
                d + 0x534, base);
}
