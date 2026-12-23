// REL unit: vv2dSceneInfoManager_getMetaObject. Builds the class meta object once through
// fn_80057240 and hands back a counted reference.
#include "rel/vv_scene.h"

extern "C" {
void igInfoManager_getMetaObject(Ref* out);
void fn_1_19F144();
void fn_1_1ED358();
void fn_1_1ECFF0();
void fn_1_1ED3AC();
extern char lbl_1_data_2AD14[];
extern char lbl_1_data_2AD04[];
}

#pragma opt_propagation off
extern "C" void vv2dSceneInfoManager_getMetaObject(Ref* out) {
    Pool58968* pool = &lbl_1_bss_58968;
    sceneOnce(pool);
    Ref b = fn_80057240(0, (u8*)pool + 0x620, (void*)igInfoManager_getMetaObject, (void*)fn_1_19F144,
                        (void*)fn_1_1ED358, lbl_1_data_2AD14, 0xAC, (void*)fn_1_1ECFF0, 0, (void*)fn_1_1ED3AC, 0,
                        (void*)lbl_1_data_2AD04);
    *out = b;
}
