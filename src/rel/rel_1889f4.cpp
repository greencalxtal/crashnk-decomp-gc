// REL unit .text 0x1889F4..0x188B40: getMetaObject of a compound meta field class, retail fn_1_1889F4.
#include "rel/meta_reg.h"

extern "C" {
void igCompoundMetaField_getMetaObject(Ref* out);
void fn_1_1888B0();
void fn_1_188B94();
void fn_1_188B40();
extern char lbl_1_data_2048C[];
extern char lbl_1_data_20484[];

void fn_1_1889F4(Ref* out) {
    u8* b = lbl_1_bss_49DC8;
    reg_once(b);
    Ref r = fn_80057240(0, b + 0x27C, (void*)igCompoundMetaField_getMetaObject, (void*)fn_1_188B94, (void*)fn_1_188B40,
                        lbl_1_data_2048C, 0x38, (void*)fn_1_1888B0, 0, 0, 0, lbl_1_data_20484);
    *out = r;
}
}
