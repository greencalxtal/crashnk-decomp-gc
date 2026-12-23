// REL unit .text 0x1EB9F8..0x1EBB4C: vvSceneInfo_getMetaObject.
// Builds the class meta object once through fn_80057240 and hands back a
// counted reference.
#include "rel/vv_scene.h"

extern "C" {
void vvRemovableInfo_getMetaObject(Ref* out);
void fn_1_1EBBA0();
void fn_1_1EBB4C();
void fn_1_1EB888();
void fn_1_1EBBB0();
extern char lbl_1_data_2AB34[];
extern char lbl_1_data_2AB2C[];
}

#pragma opt_propagation off
extern "C" void vvSceneInfo_getMetaObject(Ref* out) {
    Pool58968* pool = &lbl_1_bss_58968;
    sceneOnce(pool);
    Ref b = fn_80057240(0, &pool->sceneInfo, (void*)vvRemovableInfo_getMetaObject, (void*)fn_1_1EBBA0,
                        (void*)fn_1_1EBB4C, lbl_1_data_2AB34, 0x20, (void*)fn_1_1EB888, 0, (void*)fn_1_1EBBB0, 0,
                        (void*)lbl_1_data_2AB2C);
    *out = b;
}
