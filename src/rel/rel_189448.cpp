// REL unit .text 0x189448..0x18959C: getMetaObject of a class with a field table, retail fn_1_189448.
#include "rel/meta_reg.h"

extern "C" {
void fn_80058D54(Ref* out);
void fn_1_189364();
void fn_1_17D784();
void fn_1_1895F0();
void fn_1_18959C();
extern char lbl_1_data_20508[];
extern char lbl_1_data_20500[];

void fn_1_189448(Ref* out) {
    u8* b = lbl_1_bss_49DC8;
    reg_once(b);
    Ref r = fn_80057240(0, b + 0x294, (void*)fn_80058D54, (void*)fn_1_17D784, (void*)fn_1_18959C,
                        lbl_1_data_20508, 0x14, (void*)fn_1_189364, 0, (void*)fn_1_1895F0, 0, lbl_1_data_20500);
    *out = r;
}
}
