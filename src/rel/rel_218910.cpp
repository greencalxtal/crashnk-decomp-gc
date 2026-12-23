// main_rel unit .text 0x218910-0x218A64
// vvSortNode_getMetaObject.
#include "rel/vv_sortable.h"

extern "C" {
void igGroup_getMetaObject();
void fn_1_E9364();
void fn_1_218A64();
void fn_1_218734();
void fn_1_218AB8();
void fn_1_218B8C();
extern char lbl_1_data_30B70[];
}

#pragma opt_propagation off
extern "C" void vvSortNode_getMetaObject(Ref* out) {
    Pool5D580* pool = &lbl_1_bss_5D580;
    metaOnce(pool);
    Ref b = fn_80057240(0, &pool->sortNode, (void*)igGroup_getMetaObject, (void*)fn_1_E9364,
                        (void*)fn_1_218A64, lbl_1_data_30B70, 0x30, (void*)fn_1_218734, 0,
                        (void*)fn_1_218AB8, (void*)fn_1_218B8C, 0);
    *out = b;
}
