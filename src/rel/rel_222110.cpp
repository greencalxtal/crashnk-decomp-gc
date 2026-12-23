// main_rel unit .text 0x222110-0x22226C
#include "rel/vv_flare.h"

extern "C" {
void vvCorona_getMetaObject(Ref* out);
void fn_1_2222C0();
void fn_1_22226C();
void fn_1_221EF0();
void fn_1_2222D0();
void fn_1_222444();
extern char lbl_1_data_3219C[];
extern char lbl_1_data_321A4[];
}

extern "C" void vvSunFlare_getMetaObject(Ref* out) {
    Pool5EB70* b5 = &lbl_1_bss_5EB70;
    metaOnce5EB70(b5);
    Ref b = fn_80057240(0, (void*)&b5->slots[18], (void*)vvCorona_getMetaObject,
                        (void*)fn_1_2222C0, (void*)fn_1_22226C, lbl_1_data_321A4, 0xA0,
                        (void*)fn_1_221EF0, 0, (void*)fn_1_2222D0, (void*)fn_1_222444, (void*)lbl_1_data_3219C);
    *out = b;
}
