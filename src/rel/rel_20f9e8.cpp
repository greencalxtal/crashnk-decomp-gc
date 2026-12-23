// REL unit .text 0x20F9E8..0x20FB3C: igVoiceGroup_getMetaObject.
// Builds the class meta object once through fn_80057240 and hands back a
// counted reference.
#include "rel/vv_volume.h"

extern "C" {
void igNamedObject_getMetaObject(Ref* out);
void fn_1_18B15C();
void fn_1_20FB3C();
void fn_1_20F8B0();
void fn_1_20FB90();
extern char lbl_1_data_2F204[];
extern char lbl_1_data_2F1FC[];
}

#pragma opt_propagation off
extern "C" void igVoiceGroup_getMetaObject(Ref* out) {
    Pool5D288* pool = &lbl_1_bss_5D288;
    volumeOnce(pool);
    Ref b = fn_80057240(0, &pool->voiceGroupMeta, (void*)igNamedObject_getMetaObject, (void*)fn_1_18B15C,
                        (void*)fn_1_20FB3C, lbl_1_data_2F204, 0x10, (void*)fn_1_20F8B0, 0, (void*)fn_1_20FB90, 0,
                        (void*)lbl_1_data_2F1FC);
    *out = b;
}
