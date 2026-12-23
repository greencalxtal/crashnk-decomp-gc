// REL unit .text 0x1E1E64..0x1E1FB0: meta object accessor, parent igBitmapFont.
#include "rel/vv_reg_55528.h"

extern "C" {
void igBitmapFont_getMetaObject(Ref* out);
void fn_1_1E1C88();
void fn_1_1E1FB0();
void fn_1_1E2004();
void fn_1_1E2014();
extern char lbl_1_data_293E0[];
}

#pragma opt_propagation off
extern "C" void fn_1_1E1E64(Ref* out) {
    Pool55528* pool = &lbl_1_bss_55528;
    regOnce(pool);
    Ref r = fn_80057240(0, &pool->slot2C4, (void*)igBitmapFont_getMetaObject, (void*)fn_1_1E2004,
                        (void*)fn_1_1E1FB0, lbl_1_data_293E0, 52, (void*)fn_1_1E1C88, 0, (void*)fn_1_1E2014, 0, 0);
    *out = r;
}
