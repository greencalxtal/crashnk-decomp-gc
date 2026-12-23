// REL unit: vvFrustCullTraversal_getMetaObject. Builds the class meta object once through
// fn_80057240 and hands back a counted reference.
#include "rel/vv_scene.h"

extern "C" {
void fn_8010E55C(Ref* out);
void fn_1_1ECEC0();
void fn_1_1ECE6C();
void fn_1_1EC45C();
void fn_1_1ECED0();
extern char lbl_1_data_2ACAC[];
extern char lbl_1_data_2ACA4[];
}

#pragma opt_propagation off
extern "C" void vvFrustCullTraversal_getMetaObject(Ref* out) {
    Pool58968* pool = &lbl_1_bss_58968;
    sceneOnce(pool);
    Ref b = fn_80057240(0, (u8*)pool + 0x614, (void*)fn_8010E55C, (void*)fn_1_1ECEC0,
                        (void*)fn_1_1ECE6C, lbl_1_data_2ACAC, 0x238, (void*)fn_1_1EC45C, 0, (void*)fn_1_1ECED0, 0,
                        (void*)lbl_1_data_2ACA4);
    *out = b;
}
