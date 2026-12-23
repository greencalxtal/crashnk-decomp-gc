// REL unit .text 0x1872B4..0x187408: getMetaObject of a class with a parent
// getter, retail fn_1_1872B4. Once-flags of the registration block first.
#include "rel/meta_reg.h"

extern "C" {
extern u8 lbl_1_data_20168[];
void fn_80058D54(void);
void fn_1_17D784(void);
void fn_1_187408(void);
void fn_1_1871D0(void);
void fn_1_18745C(void);

void fn_1_1872B4(Ref* out) {
    u8* b = lbl_1_bss_49DC8;
    reg_once(b);
    Ref r = fn_80057240(0, b + 0x204, (void*)fn_80058D54, (void*)fn_1_17D784, (void*)fn_1_187408,
                        lbl_1_data_20168, 0xc, (void*)fn_1_1871D0, 0, (void*)fn_1_18745C, 0, lbl_1_data_20160);
    *out = r;
}
}
