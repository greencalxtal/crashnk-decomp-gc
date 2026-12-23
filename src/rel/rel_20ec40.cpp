// REL unit .text 0x20EC40..0x20ED8C: igVolumeGroupList_getMetaObject.
// Builds the class meta object once through fn_80057240 and hands back a
// counted reference.
#include "rel/vv_volume.h"

extern "C" {
void igObjectList_getMetaObject(Ref* out);
void fn_1_17B238();
void fn_1_20ED8C();
void fn_1_20EB80();
extern char lbl_1_data_2F010[];
extern char lbl_1_data_2F018[];
}

#pragma opt_propagation off
extern "C" void igVolumeGroupList_getMetaObject(Ref* out) {
    Pool5D288* pool = &lbl_1_bss_5D288;
    volumeOnce(pool);
    Ref b = fn_80057240(0, &pool->volumeGroupList, (void*)igObjectList_getMetaObject, (void*)fn_1_17B238,
                        (void*)fn_1_20ED8C, lbl_1_data_2F018, 0x14, (void*)fn_1_20EB80, 0, 0, 0,
                        (void*)lbl_1_data_2F010);
    *out = b;
}
