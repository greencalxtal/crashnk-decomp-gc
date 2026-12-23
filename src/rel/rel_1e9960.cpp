// REL unit .text 0x1E9960..0x1E9AB4: vvSplitRegister_getMetaObject.
// Builds the class meta object once through fn_80057240 and hands back a
// counted reference.
#include "rel/vv_scene.h"

extern "C" {
void fn_80168334();
void fn_1_1E9B08();
void fn_1_1E9AB4();
void fn_1_1E9808();
void fn_1_1E9B18();
extern char lbl_1_data_2A600[];
}

#pragma opt_propagation off
extern "C" void vvSplitRegister_getMetaObject(Ref* out) {
    Pool58968* pool = &lbl_1_bss_58968;
    sceneOnce(pool);
    Ref b = fn_80057240(0, &pool->splitRegister, (void*)fn_80168334, (void*)fn_1_1E9B08,
                        (void*)fn_1_1E9AB4, lbl_1_data_2A600, 0x14, (void*)fn_1_1E9808, 0, (void*)fn_1_1E9B18, 0,
                        lbl_1_data_2A5F0);
    *out = b;
}
