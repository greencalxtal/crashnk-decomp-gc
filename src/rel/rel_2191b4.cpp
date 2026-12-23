// main_rel unit .text 0x2191B4-0x219308
// vvSortableChildList_getMetaObject.
#include "rel/vv_sortable.h"

extern "C" {
void fn_1_21910C();
void fn_1_21935C();
void igDataList_getMetaObject();
void fn_1_1887C8();
void fn_1_219308();
extern char lbl_1_data_30C8C[];
extern char lbl_1_data_30C84[];
}

extern "C" void vvSortableChildList_getMetaObject(Ref* out) {
    metaOnce(&lbl_1_bss_5D580);
    Ref b = fn_80057240(0, (void*)&lbl_1_bss_5D580.slots[0], (void*)igDataList_getMetaObject, (void*)fn_1_1887C8,
                        (void*)fn_1_219308, lbl_1_data_30C8C, 0x14, (void*)fn_1_21910C, 0, (void*)fn_1_21935C, 0,
                        (void*)lbl_1_data_30C84);
    *out = b;
}
