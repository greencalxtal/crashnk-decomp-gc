// REL unit .text 0x188628..0x188774: getMetaObject of a class (data list), retail fn_1_188628.
#include "rel/meta_reg.h"

extern "C" {
void igDataList_getMetaObject(Ref* out);
void fn_1_188580();
void fn_1_1887C8();
void fn_1_1887D8();
void fn_1_188774();
extern char lbl_1_data_2046C[];

void fn_1_188628(Ref* out) {
    u8* b = lbl_1_bss_49DC8;
    reg_once(b);
    Ref r = fn_80057240(0, b + 0x274, (void*)igDataList_getMetaObject, (void*)fn_1_1887C8, (void*)fn_1_188774,
                        lbl_1_data_2046C, 0x14, (void*)fn_1_188580, 0, (void*)fn_1_1887D8, 0, 0);
    *out = r;
}
}
