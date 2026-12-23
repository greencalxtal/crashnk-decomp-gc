// main_rel unit .text 0x1E32EC-0x1E3440

#include "rel/vv_menu_aspect.h"

extern "C" {
void igDefaultAspectElement_getMetaObject(Ref* out);
void fn_1_1E3494();
void fn_1_1E3440();
void fn_1_1E3118();
void fn_1_1E34A4();
extern char lbl_1_data_29654[];
extern char lbl_1_data_29648[];
}

#pragma opt_propagation off
extern "C" void fn_1_1E32EC(Ref* out) {
    Pool55528* pool = &lbl_1_bss_55528;
    menuOnce(pool);
    Ref b = fn_80057240(0, &pool->defaultAspect, (void*)igDefaultAspectElement_getMetaObject, (void*)fn_1_1E3494,
                        (void*)fn_1_1E3440, lbl_1_data_29654, 0x30, (void*)fn_1_1E3118, 0, (void*)fn_1_1E34A4, 0, (void*)lbl_1_data_29648);
    *out = b;
}
#pragma opt_propagation reset
