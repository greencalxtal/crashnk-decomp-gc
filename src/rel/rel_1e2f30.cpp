// main_rel unit .text 0x1E2F30-0x1E3074

#include "rel/vv_menu_aspect.h"

extern "C" {
void fn_1_1E32EC(Ref* out);
void fn_1_1E30C8();
void fn_1_1E3074();
void fn_1_1E2D40();
extern char lbl_1_data_29630[];
}

#pragma opt_propagation off
extern "C" void fn_1_1E2F30(Ref* out) {
    Pool55528* pool = &lbl_1_bss_55528;
    menuOnce(pool);
    Ref b = fn_80057240(0, &pool->gradientAspect, (void*)fn_1_1E32EC, (void*)fn_1_1E30C8,
                        (void*)fn_1_1E3074, lbl_1_data_29630, 0x30, (void*)fn_1_1E2D40, 0, 0, 0, 0);
    *out = b;
}
#pragma opt_propagation reset
