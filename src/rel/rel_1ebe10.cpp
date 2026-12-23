// REL unit .text 0x1EBE10..0x1EBF64: vvRenderer_getMetaObject.
// Builds the class meta object once through fn_80057240 and hands back a
// counted reference.
#include "rel/vv_scene.h"

extern "C" {
void igRenderer_getMetaObject(Ref* out);
void fn_1_1990B0();
void fn_1_1EBF64();
void fn_1_1EBC70();
void fn_1_1EBFB8();
extern char lbl_1_data_2AB98[];
extern char lbl_1_data_2AB88[];
}

#pragma opt_propagation off
extern "C" void vvRenderer_getMetaObject(Ref* out) {
    Pool58968* pool = &lbl_1_bss_58968;
    sceneOnce(pool);
    Ref b = fn_80057240(0, &pool->renderer, (void*)igRenderer_getMetaObject, (void*)fn_1_1990B0,
                        (void*)fn_1_1EBF64, lbl_1_data_2AB98, 0x20, (void*)fn_1_1EBC70, 0, (void*)fn_1_1EBFB8, 0,
                        (void*)lbl_1_data_2AB88);
    *out = b;
}
