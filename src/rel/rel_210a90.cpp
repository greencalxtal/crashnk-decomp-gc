// REL unit .text 0x210A90..0x210BDC: igSourceList_getMetaObject.
// Builds the class meta object once through fn_80057240 and hands back a
// counted reference.
#include "rel/vv_volume.h"

extern "C" {
void igObjectList_getMetaObject(Ref* out);
void fn_1_17B238();
void fn_1_210BDC();
void fn_1_2109D0();
extern char lbl_1_data_2F50C[];
extern char lbl_1_data_2F504[];
}

#pragma opt_propagation off
extern "C" void igSourceList_getMetaObject(Ref* out) {
    Pool5D288* pool = &lbl_1_bss_5D288;
    volumeOnce(pool);
    Ref b = fn_80057240(0, &pool->sourceList, (void*)igObjectList_getMetaObject, (void*)fn_1_17B238,
                        (void*)fn_1_210BDC, lbl_1_data_2F50C, 0x14, (void*)fn_1_2109D0, 0, 0, 0,
                        (void*)lbl_1_data_2F504);
    *out = b;
}
