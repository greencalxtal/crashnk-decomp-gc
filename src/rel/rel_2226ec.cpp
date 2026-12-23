// main_rel unit .text 0x2226EC-0x222848
#include "rel/vv_flare.h"

extern "C" {
void vvSunFlare_getMetaObject(Ref* out);
void fn_1_22289C();
void fn_1_222848();
void fn_1_222484();
void fn_1_2228AC();
void fn_1_222A28();
extern char lbl_1_data_321EC[];
extern char lbl_1_data_321FC[];
}

extern "C" void vvSunFlare2_getMetaObject(Ref* out) {
    Pool5EB70* b5 = &lbl_1_bss_5EB70;
    metaOnce5EB70(b5);
    Ref b = fn_80057240(0, (void*)&b5->slots[23], (void*)vvSunFlare_getMetaObject,
                        (void*)fn_1_22289C, (void*)fn_1_222848, lbl_1_data_321FC, 0xAC,
                        (void*)fn_1_222484, 0, (void*)fn_1_2228AC, (void*)fn_1_222A28, (void*)lbl_1_data_321EC);
    *out = b;
}
