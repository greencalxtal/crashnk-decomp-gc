// REL unit .text 0x22C24C..0x22C45C: instantiate helper of the 0x24-byte light state set.
#include "rel/vv_light_set.h"

extern "C" void* lbl_1_data_332F0[];

struct LightSetA : SetGroup {
    
    LightSetA() { vt = lbl_1_data_332F0; }
    ~LightSetA() { vt = lbl_1_data_332F0; }
};

extern "C" s32 fn_1_22C24C() {
    LightSetA* p = new LightSetA;
    s32 r = *(s32*)((char*)p + lbl_802329D0->off);
    delete p;
    return r;
}
