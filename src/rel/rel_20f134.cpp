// REL unit .text 0x20F134..0x20F33C: igVolumeGroup meta field registration
// and igVolumeControl instantiate.
#define VV_FIND_ONE_ARG // fn_80056B18: retail leaves r4 stale
#include "rel/vv_volume.h"

extern "C" char lbl_1_data_30454[];

struct VolumeControl : ObjBase {
    RefT r8;
    u32 fC;
    u8 pad10[0x18 - 0x10];
    VolumeControl() {
        vt = (void**)lbl_1_data_30454;
        r8.p = 0;
        fC = 0;
    }
    ~VolumeControl() { vt = (void**)lbl_1_data_30454; }
};

#pragma opt_propagation off
extern "C" void fn_1_20F134() {
    char* str = lbl_1_data_2F010;
    void* m = (void*)lbl_1_bss_5D398;
    s32 idx = fn_80056B18(m);
    fn_800566BC(m, str + 0x34, 6);
    SceneField* f = (SceneField*)fn_80056674(m, idx);
    f->f38 = sceneTexType(&lbl_1_bss_5D398);
    f = (SceneField*)fn_80056674(m, idx + 1);
    f->f38 = sceneTexType(&lbl_1_bss_5D394);
    f->f34 = 1;
    fn_8003A1D4(fn_80056674(m, idx + 2), lbl_1_rodata_176E0);
    fn_8003A1D4(fn_80056674(m, idx + 3), lbl_1_rodata_176E0);
    fn_80056738(m, str + 0x94, str + 0xAC, str + 0xC4, idx);
}

#pragma opt_propagation reset

extern "C" s32 fn_1_20F27C() {
    VolumeControl* p = new VolumeControl;
    s32 r = *(s32*)((char*)p + lbl_802329D0->off);
    delete p;
    return r;
}
