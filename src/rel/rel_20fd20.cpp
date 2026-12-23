// REL unit .text 0x20FD20..0x20FE6C: igStreamingSource_getMetaObject.
// Builds the class meta object once through fn_80057240 and hands back a
// counted reference.
#include "rel/vv_volume.h"

extern "C" {
void igVolumeControl_getMetaObject(Ref* out);
void fn_1_20FEC0();
void fn_1_20FE6C();
void fn_1_20FED0();
void fn_1_210018();
extern char lbl_1_data_2F338[];
}

#pragma opt_propagation off
extern "C" void igStreamingSource_getMetaObject(Ref* out) {
    Pool5D288* pool = &lbl_1_bss_5D288;
    volumeOnce(pool);
    Ref b = fn_80057240(1, &pool->streamingSource, (void*)igVolumeControl_getMetaObject, (void*)fn_1_20FEC0,
                        (void*)fn_1_20FE6C, lbl_1_data_2F338, 0x28, 0, 0, (void*)fn_1_20FED0, (void*)fn_1_210018,
                        0);
    *out = b;
}
