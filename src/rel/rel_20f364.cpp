// REL unit .text 0x20F364..0x20F4B8: igVolumeControl_getMetaObject.
// Builds the class meta object once through fn_80057240 and hands back a
// counted reference.
#include "rel/vv_volume.h"

extern "C" {
void fn_80058D54(Ref* out);
void fn_1_17D784();
void fn_1_20F4B8();
void fn_1_20F27C();
void fn_1_20F50C();
extern char lbl_1_data_2F168[];
extern char lbl_1_data_2F170[];
}

#pragma opt_propagation off
extern "C" void igVolumeControl_getMetaObject(Ref* out) {
    Pool5D288* pool = &lbl_1_bss_5D288;
    volumeOnce(pool);
    Ref b = fn_80057240(0, &pool->volumeControl, (void*)fn_80058D54, (void*)fn_1_17D784,
                        (void*)fn_1_20F4B8, lbl_1_data_2F170, 0x18, (void*)fn_1_20F27C, 0, (void*)fn_1_20F50C, 0,
                        (void*)lbl_1_data_2F168);
    *out = b;
}
