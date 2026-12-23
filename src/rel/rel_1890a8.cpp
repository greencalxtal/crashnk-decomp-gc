// REL unit .text 0x1890A8..0x1891FC: getMetaObject of an object list class, retail fn_1_1890A8.
#include "rel/meta_reg.h"

extern "C" {
void igObjectList_getMetaObject(Ref* out);
void fn_1_17B238();
void fn_1_1891FC();
void fn_1_188FE8();
void fn_1_189250();
extern char lbl_1_data_204D0[];
extern char lbl_1_data_204C8[];

void fn_1_1890A8(Ref* out) {
    u8* b = lbl_1_bss_49DC8;
    reg_once(b);
    Ref r = fn_80057240(0, b + 0x288, (void*)igObjectList_getMetaObject, (void*)fn_1_17B238, (void*)fn_1_1891FC,
                        lbl_1_data_204D0, 0x18, (void*)fn_1_188FE8, 0, (void*)fn_1_189250, 0, lbl_1_data_204C8);
    *out = r;
}
}
