// REL unit .text 0x1E9E54..0x1E9F98: vvSplitDispatcher_getMetaObject.
// Builds the class meta object once through fn_80057240 and hands back a
// counted reference.
#include "rel/vv_scene.h"

extern "C" {
void igEventDispatcher_getMetaObject(Ref* out);
void fn_1_1E9FEC();
void fn_1_1E9F98();
void fn_1_1E9CCC();
extern char lbl_1_data_2A680[];
}

#pragma opt_propagation off
extern "C" void vvSplitDispatcher_getMetaObject(Ref* out) {
    Pool58968* pool = &lbl_1_bss_58968;
    sceneOnce(pool);
    Ref b = fn_80057240(0, &pool->splitDispatcher, (void*)igEventDispatcher_getMetaObject, (void*)fn_1_1E9FEC,
                        (void*)fn_1_1E9F98, lbl_1_data_2A680, 0x14, (void*)fn_1_1E9CCC, 0, 0, 0, 0);
    *out = b;
}
