// main_rel unit .text 0x219F20-0x21A074
// vvMultiTextureBindAttr_getMetaObject.
#include "rel/vv_sortable.h"

extern "C" {
void fn_1_219DD0();
void fn_1_21A0C8();
void fn_800983C0();
void fn_1_E9418();
void fn_1_21A074();
extern char lbl_1_data_30D6C[];
extern char lbl_1_data_30D64[];
}

extern "C" void vvMultiTextureBindAttr_getMetaObject(Ref* out) {
    metaOnce(&lbl_1_bss_5D580);
    Ref b = fn_80057240(0, (void*)&lbl_1_bss_5D580.slots[9], (void*)fn_800983C0, (void*)fn_1_E9418,
                        (void*)fn_1_21A074, lbl_1_data_30D6C, 0x1C, (void*)fn_1_219DD0, 0, (void*)fn_1_21A0C8, 0,
                        (void*)lbl_1_data_30D64);
    *out = b;
}
