// REL unit .text 0x20FB90..0x20FCB8: meta fields of igVoiceGroup and a lazy enum lookup.
#define VV_FIND_ONE_ARG
#include "rel/vv_volume.h"

extern "C" {
void* fn_80054328(void* a, void* b, void* c, int n);
extern void* lbl_1_bss_5D3D8[];  // meta object
extern u32 lbl_1_bss_5D3F0;
extern u32 lbl_1_bss_5D430;
}

static inline void* meta(void** p) { return *p; }
static inline SceneField* field(void* m, s32 idx) { return (SceneField*)fn_80056674(m, idx); }

#pragma opt_propagation off
extern "C" void fn_1_20FB90() {
    char* str = lbl_1_data_2F010;
    void* m = meta(lbl_1_bss_5D3D8);
    s32 base = fn_80056B18(m);
    fn_800566BC(m, str + 0x204, 1);
    SceneField* f = field(m, base);
    f->f38 = sceneTexType(&lbl_1_bss_5D430);
    f->f34 = 1;
    fn_80056738(m, str + 0x214, str + 0x218, str + 0x21C, base);
}

extern "C" u32 fn_1_20FC5C() {
    char* str = lbl_1_data_2F010;
    if (lbl_1_bss_5D3F0 == 0) {
        lbl_1_bss_5D3F0 = (u32)fn_80054328(str + 0x320, str + 0x2F0, str + 0x308, 6);
    }
    return lbl_1_bss_5D3F0;
}
