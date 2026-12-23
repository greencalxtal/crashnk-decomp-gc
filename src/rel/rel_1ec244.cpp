// REL unit .text 0x1EC244..0x1EC390: vvRemovableInfo_getMetaObject.
// Builds the class meta object once through fn_80057240 and hands back a
// counted reference.
#include "rel/vv_scene.h"

extern "C" {
void igInfo_getMetaObject(Ref* out);
void fn_1_1803D8();
void fn_1_1EC390();
void fn_1_1EC128();
void fn_1_1EC3E4();
extern char lbl_1_data_2AC28[];
}

#pragma opt_propagation off
extern "C" void vvRemovableInfo_getMetaObject(Ref* out) {
    Pool58968* pool = &lbl_1_bss_58968;
    sceneOnce(pool);
    Ref b = fn_80057240(0, &pool->removable, (void*)igInfo_getMetaObject, (void*)fn_1_1803D8,
                        (void*)fn_1_1EC390, lbl_1_data_2AC28, 0x18, (void*)fn_1_1EC128, 0, (void*)fn_1_1EC3E4, 0, 0);
    *out = b;
}
