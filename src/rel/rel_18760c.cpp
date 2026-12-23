// REL unit .text 0x18760C..0x187758: getMetaObject of a class with a 0x2C
// instance size, retail fn_1_18760C. Once-flags of the registration block first.
#include "rel/meta_reg.h"

extern "C" {
extern u8 lbl_1_data_201E4[];
void fn_80058D54(void);
void fn_1_17D784(void);
void fn_1_187528(void);
void fn_1_187758(void);
void fn_1_1877AC(void);

void fn_1_18760C(Ref* out) {
    u8* b = lbl_1_bss_49DC8;
    reg_once(b);
    Ref r = fn_80057240(0, b + 0x210, (void*)fn_80058D54, (void*)fn_1_17D784, (void*)fn_1_187758,
                        lbl_1_data_201E4, 0x2c, (void*)fn_1_187528, 0, (void*)fn_1_1877AC, 0, 0);
    *out = r;
}
}
