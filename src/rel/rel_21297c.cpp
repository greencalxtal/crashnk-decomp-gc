// main_rel unit .text 0x21297C-0x212AC0
// Names are placeholders: only offsets, symbols and callees are verified from retail.
#include "rel/vv_volume.h"

extern "C" {
void igDataList_getMetaObject(Ref* out);
void fn_1_1887C8();
void fn_1_212AC0();
void fn_1_2128D4();
extern char lbl_1_data_2FDEC[];
}

#pragma opt_propagation off
extern "C" void igGamecubeStreamList_getMetaObject(Ref* out) {
    Pool5D288* pool = &lbl_1_bss_5D288;
    volumeOnce(pool);
    Ref b = fn_80057240(0, &pool->streamList, (void*)igDataList_getMetaObject, (void*)fn_1_1887C8,
                        (void*)fn_1_212AC0, lbl_1_data_2FDEC, 0x14, (void*)fn_1_2128D4, 0, 0, 0,
                        0);
    *out = b;
}
