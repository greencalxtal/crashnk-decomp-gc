// REL unit .text 0x1EA32C..0x1EA480: vvSplitInfoManager_getMetaObject.
// Builds the class meta object once through fn_80057240 and hands back a
// counted reference.
#include "rel/vv_scene.h"

extern "C" {
void igInfoManager_getMetaObject(Ref* out);
void fn_1_19F144();
void fn_1_1EA480();
void fn_1_1EA03C();
void fn_1_1EA4D4();
extern char lbl_1_data_2A6A0[];
extern char lbl_1_data_2A694[];
}

#pragma opt_propagation off
extern "C" void vvSplitInfoManager_getMetaObject(Ref* out) {
    Pool58968* pool = &lbl_1_bss_58968;
    sceneOnce(pool);
    Ref b = fn_80057240(0, &pool->splitInfoManager, (void*)igInfoManager_getMetaObject, (void*)fn_1_19F144,
                        (void*)fn_1_1EA480, lbl_1_data_2A6A0, 0x268, (void*)fn_1_1EA03C, 0, (void*)fn_1_1EA4D4, 0,
                        lbl_1_data_2A694);
    *out = b;
}
