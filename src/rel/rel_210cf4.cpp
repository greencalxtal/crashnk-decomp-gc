// REL unit .text 0x210CF4..0x210E40: igSource_getMetaObject.
// Builds the class meta object once through fn_80057240 and hands back a
// counted reference.
#include "rel/vv_volume.h"

extern "C" {
void igVolumeControl_getMetaObject(Ref* out);
void fn_1_20FEC0();
void fn_1_210E40();
void fn_1_210E94();
extern char lbl_1_data_2F690[];
extern char lbl_1_data_2F688[];
}

#pragma opt_propagation off
extern "C" void igSource_getMetaObject(Ref* out) {
    Pool5D288* pool = &lbl_1_bss_5D288;
    volumeOnce(pool);
    Ref b = fn_80057240(1, &pool->sourceMeta, (void*)igVolumeControl_getMetaObject, (void*)fn_1_20FEC0,
                        (void*)fn_1_210E40, lbl_1_data_2F690, 0x4C, 0, 0, (void*)fn_1_210E94, 0,
                        (void*)lbl_1_data_2F688);
    *out = b;
}
