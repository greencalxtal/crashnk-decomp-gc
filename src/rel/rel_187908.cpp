// REL unit .text 0x187908..0x187A5C: getMetaObject of a class with a parent
// getter, retail fn_1_187908. Once-flags of the registration block first.
#include "rel/meta_reg.h"

extern "C" {
extern u8 lbl_1_data_20268[];
extern u8 lbl_1_data_20270[];
void fn_80058D54(void);
void fn_1_17D784(void);
void fn_1_187824(void);
void fn_1_187A5C(void);
void fn_1_187AB0(void);

void fn_1_187908(Ref* out) {
    u8* b = lbl_1_bss_49DC8;
    reg_once(b);
    Ref r = fn_80057240(0, b + 0x230, (void*)fn_80058D54, (void*)fn_1_17D784, (void*)fn_1_187A5C,
                        lbl_1_data_20270, 0xc, (void*)fn_1_187824, 0, (void*)fn_1_187AB0, 0, lbl_1_data_20268);
    *out = r;
}
}
