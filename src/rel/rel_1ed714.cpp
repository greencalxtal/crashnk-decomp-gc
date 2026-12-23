// REL unit: vv2dSceneInfo_getMetaObject. Builds the class meta object once through
// fn_80057240 and hands back a counted reference.
#include "rel/vv_scene.h"

extern "C" {
void vvRemovableInfo_getMetaObject(Ref* out);
void fn_1_1EBBA0();
void fn_1_1ED868();
void fn_1_1ED568();
void fn_1_1ED8BC();
extern char lbl_1_data_2ADD0[];
extern char lbl_1_data_2ADC8[];
}

#pragma opt_propagation off
extern "C" void vv2dSceneInfo_getMetaObject(Ref* out) {
    Pool58968* pool = &lbl_1_bss_58968;
    sceneOnce(pool);
    Ref b = fn_80057240(0, (u8*)pool + 0x63C, (void*)vvRemovableInfo_getMetaObject, (void*)fn_1_1EBBA0,
                        (void*)fn_1_1ED868, lbl_1_data_2ADD0, 0x30, (void*)fn_1_1ED568, 0, (void*)fn_1_1ED8BC, 0,
                        (void*)lbl_1_data_2ADC8);
    *out = b;
}
