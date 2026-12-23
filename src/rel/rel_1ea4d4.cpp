// REL unit .text 0x1EA4D4..0x1EA6D4: SplitInfoManager field setup.
#define VV_FIND_ONE_ARG
#include "rel/vv_scene.h"

extern "C" {
extern void* lbl_1_bss_58E94;
extern u32 lbl_802397F0;
extern u32 lbl_802392C8;
void fn_80069550(void* field, const char* value);
}

static inline void* loadSlot(void** slot) { return *slot; }

#pragma opt_propagation off
extern "C" void fn_1_1EA4D4() {
    void* meta = loadSlot(&lbl_1_bss_58E94);
    char* d = lbl_1_data_2A5F0;
    s32 base = fn_80056B18(meta);
    fn_800566BC(meta, d + 0xC4, 0xC);
    SceneField* f;
    f = (SceneField*)fn_80056674(meta, base + 1);
    f->f38 = sceneTexType(&lbl_802397F0);
    f->f40 = 4;
    *(u32*)&((SceneField*)fn_80056674(meta, base + 2))->f34 = 4;
    *(u32*)&((SceneField*)fn_80056674(meta, base + 3))->f34 = 4;
    f = (SceneField*)fn_80056674(meta, base + 4);
    f->f38 = sceneTexType(&lbl_802392C8);
    f->f40 = 4;
    f = (SceneField*)fn_80056674(meta, base + 5);
    f->f38 = sceneTexType(&lbl_802392C8);
    f->f40 = 4;
    fn_80069550(fn_80056674(meta, base + 7), d + 0x25C);
    fn_80069550(fn_80056674(meta, base + 8), d + 0x264);
    fn_80069550(fn_80056674(meta, base + 9), d + 0x26C);
    fn_80069550(fn_80056674(meta, base + 10), d + 0x278);
    ((SceneField*)fn_80056674(meta, base + 11))->f26 = 0;
    fn_80056738(meta, d + 0x1CC, d + 0x1FC, d + 0x22C, base);
}
