// REL unit .text 0x20EE20..0x20EF64: igVolumeGroup instantiate (allocate,
// construct, read one member, destroy).
#include "rel/vv_scene.h"

extern "C" char lbl_1_data_30850[];

struct VolumeGroup : SceneBase {
    u8 padC[0x14 - 0xC];
    RefT r14, r18;
    u8 pad1C[0x24 - 0x1C];
    VolumeGroup() {
        vt = (void**)lbl_1_data_30850;
        r14.p = 0;
        r18.p = 0;
    }
    ~VolumeGroup() { vt = (void**)lbl_1_data_30850; }
};

extern "C" s32 fn_1_20EE20() {
    VolumeGroup* p = new VolumeGroup;
    s32 r = *(s32*)((char*)p + lbl_802329D0->off);
    delete p;
    return r;
}
