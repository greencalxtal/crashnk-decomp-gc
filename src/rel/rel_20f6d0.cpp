// REL unit .text 0x20F6D0..0x20F81C: igVoiceGroupList_getMetaObject.
// Builds the class meta object once through fn_80057240 and hands back a
// counted reference.
#include "rel/vv_volume.h"

extern "C" {
void igObjectList_getMetaObject(Ref* out);
void fn_1_17B238();
void fn_1_20F81C();
void fn_1_20F610();
extern char lbl_1_data_2F1E0[];
extern char lbl_1_data_2F1E8[];
}

#pragma opt_propagation off
extern "C" void igVoiceGroupList_getMetaObject(Ref* out) {
    Pool5D288* pool = &lbl_1_bss_5D288;
    volumeOnce(pool);
    Ref b = fn_80057240(0, &pool->voiceGroupList, (void*)igObjectList_getMetaObject, (void*)fn_1_17B238,
                        (void*)fn_1_20F81C, lbl_1_data_2F1E8, 0x14, (void*)fn_1_20F610, 0, 0, 0,
                        (void*)lbl_1_data_2F1E0);
    *out = b;
}
