// main_rel unit .text 0x219B64-0x219CB8
// Meta-object registration.
#include "rel/vv_sortable.h"

extern "C" {
void fn_1_219988();
void fn_1_219D0C();
void fn_1_219D90();
void igGroup_getMetaObject();
void fn_1_E9364();
void fn_1_219CB8();
extern char lbl_1_data_30D30[];
}

extern "C" void fn_1_219B64(Ref* out) {
    metaOnce(&lbl_1_bss_5D580);
    Ref b = fn_80057240(0, (void*)&lbl_1_bss_5D580.slots[7], (void*)igGroup_getMetaObject, (void*)fn_1_E9364,
                        (void*)fn_1_219CB8, lbl_1_data_30D30, 0x24, (void*)fn_1_219988, 0, (void*)fn_1_219D0C, (void*)fn_1_219D90,
                        0);
    *out = b;
}
