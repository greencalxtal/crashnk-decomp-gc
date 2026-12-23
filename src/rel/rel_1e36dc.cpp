// main_rel unit .text 0x1E36DC-0x1E3828

#include "rel/vv_menu_aspect.h"

extern "C" {
void igBasicColorChanger_getMetaObject(Ref* out);
void fn_1_1E387C();
void fn_1_1E3828();
void fn_1_1E3618();
void fn_1_1E388C();
extern char lbl_1_data_296E0[];
}

#pragma opt_propagation off
extern "C" void fn_1_1E36DC(Ref* out) {
    Pool55528* pool = &lbl_1_bss_55528;
    menuOnce(pool);
    Ref b = fn_80057240(0, &pool->gradientColor, (void*)igBasicColorChanger_getMetaObject, (void*)fn_1_1E387C,
                        (void*)fn_1_1E3828, lbl_1_data_296E0, 0x64, (void*)fn_1_1E3618, 0, (void*)fn_1_1E388C, 0, 0);
    *out = b;
}
#pragma opt_propagation reset
