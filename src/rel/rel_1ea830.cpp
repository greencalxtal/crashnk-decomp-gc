// REL unit .text 0x1EA830..0x1EA97C: vvSplitInfo_getMetaObject.
// Builds the class meta object once through fn_80057240 and hands back a
// counted reference.
#include "rel/vv_scene.h"

extern "C" {
void igInfo_getMetaObject(Ref* out);
void fn_1_1803D8();
void fn_1_1EA97C();
void fn_1_1EA714();
void fn_1_1EA9D0();
extern char lbl_1_data_2A874[];
}

#pragma opt_propagation off
extern "C" void vvSplitInfo_getMetaObject(Ref* out) {
    Pool58968* pool = &lbl_1_bss_58968;
    sceneOnce(pool);
    Ref b = fn_80057240(0, &pool->splitInfo, (void*)igInfo_getMetaObject, (void*)fn_1_1803D8,
                        (void*)fn_1_1EA97C, lbl_1_data_2A874, 0x24, (void*)fn_1_1EA714, 0, (void*)fn_1_1EA9D0, 0,
                        0);
    *out = b;
}
