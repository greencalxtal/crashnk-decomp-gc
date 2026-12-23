// REL unit .text 0x187FA0..0x1880F4: getMetaObject of a class with a 0x44-byte
// instance size, retail fn_1_187FA0. Once-flags of the registration block first.
#include "rel/meta_reg.h"

extern "C" {
extern u8 lbl_1_data_20348[];
extern u8 lbl_1_data_20350[];
void fn_80058D54(void);
void fn_1_17D784(void);
void fn_1_187EBC(void);
void fn_1_188148(void);
void fn_1_1880F4(void);

void fn_1_187FA0(Ref* out) {
    u8* b = lbl_1_bss_49DC8;
    reg_once(b);
    Ref r = fn_80057240(0, b + 0x244, (void*)fn_80058D54, (void*)fn_1_17D784, (void*)fn_1_1880F4,
                        lbl_1_data_20350, 0x44, (void*)fn_1_187EBC, 0, (void*)fn_1_188148, 0, lbl_1_data_20348);
    *out = r;
}
}
