// REL unit .text 0x20F8B0..0x20F9C0: default-word probe of igVoiceGroup (0x10 bytes).
#include "rel/vv_volume.h"

extern "C" char lbl_1_data_30354[];

struct VoiceGroup : SceneBase {
    RefT rC;  // 0x0C
    VoiceGroup() {
        vt = (void**)lbl_1_data_30354;
        rC.p = 0;
    }
    ~VoiceGroup() { vt = (void**)lbl_1_data_30354; }
};

extern "C" u32 fn_1_20F8B0() {
    VoiceGroup* obj = new VoiceGroup;
    u32 value = *(u32*)((char*)obj + lbl_802329D0->off);
    delete obj;
    return value;
}
