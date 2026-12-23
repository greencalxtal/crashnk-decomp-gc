// REL unit .text 0x1E27D8..0x1E292C: meta object accessor, parent igGuiComponentAspect.
#include "rel/vv_reg_55528.h"

extern "C" {
void igGuiComponentAspect_getMetaObject(Ref* out);
void fn_1_198B90();
void fn_1_1E292C();
void fn_1_1E26A8();
void fn_1_1E2980();
extern char lbl_1_data_295AC[];
extern char lbl_1_data_295A0[];
}

#pragma opt_propagation off
extern "C" void fn_1_1E27D8(Ref* out) {
    Pool55528* pool = &lbl_1_bss_55528;
    regOnce(pool);
    Ref r = fn_80057240(0, &pool->slot3B8, (void*)igGuiComponentAspect_getMetaObject, (void*)fn_1_198B90,
                        (void*)fn_1_1E292C, lbl_1_data_295AC, 48, (void*)fn_1_1E26A8, 0, (void*)fn_1_1E2980, 0, lbl_1_data_295A0);
    *out = r;
}
