// REL unit .text 0x1E2340..0x1E2494: meta object accessor, parent igGeometryElement.
#include "rel/vv_reg_55528.h"

extern "C" {
void igGeometryElement_getMetaObject(Ref* out);
void fn_1_19D954();
void fn_1_1E2494();
void fn_1_1E2138();
void fn_1_1E24E8();
extern char lbl_1_data_29470[];
extern char lbl_1_data_29460[];
}

#pragma opt_propagation off
extern "C" void fn_1_1E2340(Ref* out) {
    Pool55528* pool = &lbl_1_bss_55528;
    regOnce(pool);
    Ref r = fn_80057240(0, &pool->slot2F0, (void*)igGeometryElement_getMetaObject, (void*)fn_1_19D954,
                        (void*)fn_1_1E2494, lbl_1_data_29470, 84, (void*)fn_1_1E2138, 0, (void*)fn_1_1E24E8, 0, lbl_1_data_29460);
    *out = r;
}
