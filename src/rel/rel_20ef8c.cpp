// REL unit .text 0x20EF8C..0x20F0E0: igVolumeGroup_getMetaObject.
// Builds the class meta object once through fn_80057240 and hands back a
// counted reference.
#include "rel/vv_volume.h"

extern "C" {
void igNamedObject_getMetaObject(Ref* out);
void fn_1_18B15C();
void fn_1_20F0E0();
void fn_1_20EE20();
void fn_1_20F134();
extern char lbl_1_data_2F02C[];
extern char lbl_1_data_2F034[];
}

#pragma opt_propagation off
extern "C" void igVolumeGroup_getMetaObject(Ref* out) {
    Pool5D288* pool = &lbl_1_bss_5D288;
    volumeOnce(pool);
    Ref b = fn_80057240(0, &pool->volumeGroup, (void*)igNamedObject_getMetaObject, (void*)fn_1_18B15C,
                        (void*)fn_1_20F0E0, lbl_1_data_2F034, 0x24, (void*)fn_1_20EE20, 0, (void*)fn_1_20F134, 0,
                        (void*)lbl_1_data_2F02C);
    *out = b;
}
