// REL unit .text 0x210830..0x21097C: igNonRefCountedSourceList_getMetaObject.
// Builds the class meta object once through fn_80057240 and hands back a
// counted reference.
#include "rel/vv_volume.h"

extern "C" {
void igNonRefCountedObjectList_getMetaObject(Ref* out);
void fn_1_1FA95C();
void fn_1_21097C();
void fn_1_210770();
extern char lbl_1_data_2F4E8[];
extern char lbl_1_data_2F4E0[];
}

#pragma opt_propagation off
extern "C" void igNonRefCountedSourceList_getMetaObject(Ref* out) {
    Pool5D288* pool = &lbl_1_bss_5D288;
    volumeOnce(pool);
    Ref b = fn_80057240(0, &pool->nonRefSourceList, (void*)igNonRefCountedObjectList_getMetaObject, (void*)fn_1_1FA95C,
                        (void*)fn_1_21097C, lbl_1_data_2F4E8, 0x14, (void*)fn_1_210770, 0, 0, 0,
                        (void*)lbl_1_data_2F4E0);
    *out = b;
}
