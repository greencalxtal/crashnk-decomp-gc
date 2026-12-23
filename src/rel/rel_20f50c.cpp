// REL unit .text 0x20F50C..0x20F610: igVolumeControl meta field registration.
#define VV_FIND_ONE_ARG // fn_80056B18: retail leaves r4 stale
#include "rel/vv_volume.h"

#pragma opt_propagation off
extern "C" void fn_1_20F50C() {
    char* str = lbl_1_data_2F010;
    void* m = (void*)lbl_1_bss_5D3C0;
    s32 idx = fn_80056B18(m);
    fn_800566BC(m, str + 0x170, 4);
    u8* first = fn_80056674(m, idx);
    *(unsigned short*)(first + 0x14) = 4;
    fn_8003A1D4(fn_80056674(m, idx + 1), lbl_1_rodata_176E0);
    fn_8003A1D4(fn_80056674(m, idx + 2), lbl_1_rodata_176E0);
    SceneField* f = (SceneField*)fn_80056674(m, idx + 3);
    f->f38 = sceneTexType(&lbl_1_bss_5D398);
    fn_80056738(m, str + 0x1A0, str + 0x1B0, str + 0x1C0, idx);
}
