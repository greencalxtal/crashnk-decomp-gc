// REL unit .text 0x18830C..0x188460: getMetaObject of a class with a parent
// getter, retail fn_1_18830C. Once-flags of the registration block first.
#include "rel/meta_reg.h"

extern "C" {
extern u8 lbl_1_data_20440[];
extern u8 lbl_1_data_20448[];
void fn_80058D54(void);
void fn_1_17D784(void);
void fn_1_188228(void);
void fn_1_188460(void);
void fn_1_1884B4(void);

void fn_1_18830C(Ref* out) {
    u8* b = lbl_1_bss_49DC8;
    reg_once(b);
    Ref r = fn_80057240(0, b + 0x26C, (void*)fn_80058D54, (void*)fn_1_17D784, (void*)fn_1_188460,
                        lbl_1_data_20448, 0xc, (void*)fn_1_188228, 0, (void*)fn_1_1884B4, 0, lbl_1_data_20440);
    *out = r;
}
}
