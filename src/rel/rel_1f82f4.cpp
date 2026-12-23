// REL unit .text 0x1F82F4..0x1F8414: field registration of
// vvSSSpriteMultiGroup2.
#include "rel/vv_scene.h"

extern "C" {
extern void* lbl_1_bss_59E44;
extern char lbl_1_data_2BEF8[];
extern u32 lbl_1_bss_59E00;
extern u32 lbl_80240A78;

#pragma opt_propagation off
void fn_1_1F82F4() {
    char* d = lbl_1_data_2BEF8;
    void* meta = lbl_1_bss_59E44;
    s32 base = fn_80056B18(meta, d);
    fn_800566BC(meta, d + 0x23C, 2);
    SceneField* f;
    f = (SceneField*)fn_80056674(meta, base);
    f->f38 = sceneTexType(&lbl_1_bss_59E00);
    f->f34 = 1;
    f = (SceneField*)fn_80056674(meta, base + 1);
    f->f38 = sceneTexType(&lbl_80240A78);
    f->f34 = 1;
    fn_80056738(meta, d + 0x25C, d + 0x264, d + 0x26C, base);
}
}
