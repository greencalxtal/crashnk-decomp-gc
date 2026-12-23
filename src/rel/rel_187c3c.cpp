// REL unit .text 0x187C3C..0x187D90: getMetaObject of an igObjectList-derived
// class, retail fn_1_187C3C. Once-flags of the registration block first.
#include "rel/meta_reg.h"

extern "C" {
extern u8 lbl_1_data_202A0[];
extern u8 lbl_1_data_202A8[];
void igObjectList_getMetaObject(Ref* out);
void fn_1_17B238(void);
void fn_1_187B7C(void);
void fn_1_187D90(void);
void fn_1_187DE4(void);

void fn_1_187C3C(Ref* out) {
    u8* b = lbl_1_bss_49DC8;
    reg_once(b);
    Ref r = fn_80057240(0, b + 0x238, (void*)igObjectList_getMetaObject, (void*)fn_1_17B238, (void*)fn_1_187D90,
                        lbl_1_data_202A8, 0x14, (void*)fn_1_187B7C, 0, (void*)fn_1_187DE4, 0, lbl_1_data_202A0);
    *out = r;
}
}
