// REL unit .text 0x1EB57C..0x1EB6D0: vvSceneInfoManager_getMetaObject.
// Builds the class meta object once through fn_80057240 and hands back a
// counted reference.
#include "rel/vv_scene.h"

extern "C" {
void igInfoManager_getMetaObject(Ref* out);
void fn_1_19F144();
void fn_1_1EB6D0();
void fn_1_1EB3F4();
void fn_1_1EB724();
extern char lbl_1_data_2AADC[];
extern char lbl_1_data_2AAD0[];
}

#pragma opt_propagation off
extern "C" void vvSceneInfoManager_getMetaObject(Ref* out) {
    Pool58968* pool = &lbl_1_bss_58968;
    sceneOnce(pool);
    Ref b = fn_80057240(0, &pool->sceneInfoManager, (void*)igInfoManager_getMetaObject, (void*)fn_1_19F144,
                        (void*)fn_1_1EB6D0, lbl_1_data_2AADC, 0x18, (void*)fn_1_1EB3F4, 0, (void*)fn_1_1EB724, 0,
                        (void*)lbl_1_data_2AAD0);
    *out = b;
}
