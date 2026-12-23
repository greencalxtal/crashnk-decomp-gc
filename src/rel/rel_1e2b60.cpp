// REL unit .text 0x1E2B60..0x1E2CAC: meta object accessor, parent igObjectList.
#include "rel/vv_reg_55528.h"

extern "C" {
void igObjectList_getMetaObject(Ref* out);
void fn_1_17B238();
void fn_1_1E2CAC();
void fn_1_1E2AA0();
extern char lbl_1_data_29614[];
extern char lbl_1_data_2960C[];
}

#pragma opt_propagation off
extern "C" void fn_1_1E2B60(Ref* out) {
    Pool55528* pool = &lbl_1_bss_55528;
    regOnce(pool);
    Ref r = fn_80057240(0, &pool->slot3C4, (void*)igObjectList_getMetaObject, (void*)fn_1_17B238,
                        (void*)fn_1_1E2CAC, lbl_1_data_29614, 20, (void*)fn_1_1E2AA0, 0, 0, 0, lbl_1_data_2960C);
    *out = r;
}
