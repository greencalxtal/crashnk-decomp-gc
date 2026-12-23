// main_rel unit .text 0x218E1C-0x218F78
// vvDynamicProjection_getMetaObject.
#include "rel/vv_sortable.h"

extern "C" {
void igAttrSet_getMetaObject();
void fn_1_E9438();
void fn_1_218F78();
void fn_1_218BAC();
void fn_1_218FCC();
void fn_1_2190EC();
extern char lbl_1_data_30C00[];
extern char lbl_1_data_30BF8[];
}

#pragma opt_propagation off
extern "C" void vvDynamicProjection_getMetaObject(Ref* out) {
    Pool5D580* pool = &lbl_1_bss_5D580;
    metaOnce(pool);
    Ref b = fn_80057240(0, &pool->dynamicProjection, (void*)igAttrSet_getMetaObject, (void*)fn_1_E9438,
                        (void*)fn_1_218F78, lbl_1_data_30C00, 0x38, (void*)fn_1_218BAC, 0,
                        (void*)fn_1_218FCC, (void*)fn_1_2190EC, (void*)lbl_1_data_30BF8);
    *out = b;
}
