// main_rel unit .text 0x2196B8-0x21980C
// vvSortableChild_getMetaObject.
#include "rel/vv_sortable.h"

extern "C" {
void fn_1_219474();
void fn_1_219860();
void igGroup_getMetaObject();
void fn_1_E9364();
void fn_1_21980C();
extern char lbl_1_data_30CB0[];
extern char lbl_1_data_30CA8[];
}

extern "C" void vvSortableChild_getMetaObject(Ref* out) {
    metaOnce(&lbl_1_bss_5D580);
    Ref b = fn_80057240(0, (void*)&lbl_1_bss_5D580.slots[2], (void*)igGroup_getMetaObject, (void*)fn_1_E9364,
                        (void*)fn_1_21980C, lbl_1_data_30CB0, 0x38, (void*)fn_1_219474, 0, (void*)fn_1_219860, 0,
                        (void*)lbl_1_data_30CA8);
    *out = b;
}
