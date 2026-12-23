// REL unit .text 0x189764..0x1898B0: getMetaObject of a data list class, retail fn_1_189764.
#include "rel/meta_reg.h"

extern "C" {
void igDataList_getMetaObject(Ref* out);
void fn_1_1887C8();
void fn_1_1896BC();
void fn_1_189904();
void fn_1_1898B0();
extern char lbl_1_data_20570[];

void fn_1_189764(Ref* out) {
    u8* b = lbl_1_bss_49DC8;
    reg_once(b);
    Ref r = fn_80057240(0, b + 0x2A4, (void*)igDataList_getMetaObject, (void*)fn_1_1887C8, (void*)fn_1_1898B0,
                        lbl_1_data_20570, 0x14, (void*)fn_1_1896BC, 0, (void*)fn_1_189904, 0, 0);
    *out = r;
}
}
