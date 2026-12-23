// REL unit .text 0x1EAE88..0x1EAFDC: vvSplitAwareRenderer_getMetaObject.
// Builds the class meta object once through fn_80057240 and hands back a
// counted reference.
#include "rel/vv_scene.h"

extern "C" {
void igRenderer_getMetaObject(Ref* out);
void fn_1_1990B0();
void fn_1_1EAFDC();
void fn_1_1EAA70();
void fn_1_1EB030();
extern char lbl_1_data_2A90C[];
extern char lbl_1_data_2A8E8[];
}

#pragma opt_propagation off
extern "C" void vvSplitAwareRenderer_getMetaObject(Ref* out) {
    Pool58968* pool = &lbl_1_bss_58968;
    sceneOnce(pool);
    Ref b = fn_80057240(0, &pool->splitRenderer, (void*)igRenderer_getMetaObject, (void*)fn_1_1990B0,
                        (void*)fn_1_1EAFDC, lbl_1_data_2A90C, 0x78, (void*)fn_1_1EAA70, 0, (void*)fn_1_1EB030, 0,
                        (void*)lbl_1_data_2A8E8);
    *out = b;
}
