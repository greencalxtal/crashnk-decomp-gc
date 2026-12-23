// REL unit .text 0x189B20..0x189C6C: getMetaObject of a compound meta field class, retail fn_1_189B20.
#include "rel/meta_reg.h"

extern "C" {
void igCompoundMetaField_getMetaObject(Ref* out);
void fn_1_188B94();
void fn_1_189C6C();
void fn_1_1899DC();
extern char lbl_1_data_20588[];
extern char lbl_1_data_20580[];

void fn_1_189B20(Ref* out) {
    u8* b = lbl_1_bss_49DC8;
    reg_once(b);
    Ref r = fn_80057240(0, b + 0x2AC, (void*)igCompoundMetaField_getMetaObject, (void*)fn_1_188B94, (void*)fn_1_189C6C,
                        lbl_1_data_20588, 0x38, (void*)fn_1_1899DC, 0, 0, 0, lbl_1_data_20580);
    *out = r;
}
}
