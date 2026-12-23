// main_rel unit .text 0x221B00-0x221C5C
#include "rel/vv_flare.h"

extern "C" {
void vvSSSpriteGroup2_getMetaObject(Ref* out);
void fn_1_201C04();
void fn_1_221C5C();
void fn_1_221930();
void fn_1_221CB0();
void fn_1_221ED0();
extern char lbl_1_data_32040[];
extern char lbl_1_data_3204C[];
}

extern "C" void vvCoronaGroup_getMetaObject(Ref* out) {
    Pool5EB70* b5 = &lbl_1_bss_5EB70;
    metaOnce5EB70(b5);
    Ref b = fn_80057240(0, (void*)&b5->slots[0], (void*)vvSSSpriteGroup2_getMetaObject,
                        (void*)fn_1_201C04, (void*)fn_1_221C5C, lbl_1_data_3204C, 0x94,
                        (void*)fn_1_221930, 0, (void*)fn_1_221CB0, (void*)fn_1_221ED0, (void*)lbl_1_data_32040);
    *out = b;
}
