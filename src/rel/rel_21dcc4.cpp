// REL unit .text 0x21DCC4..0x21DE10: fn_1_21DCC4.
// Builds the class meta object once through fn_80057240 and hands back a
// counted reference.
#include "rel/vv_arc.h"

extern "C" {
void fn_1_21DC1C();
void fn_1_21DE64();
void fn_1_21DE10();
void fn_1_1887C8();
void igDataList_getMetaObject();
extern char lbl_1_data_316CC[];
}

extern "C" void fn_1_21DCC4(FRt** out) {
    FRt* v[2];
    ArcBss* b = &lbl_1_bss_5E020;
    arcOnce(b);
    fn_80057240_out(&v[0], 0, &b->list540, (void*)igDataList_getMetaObject, (void*)fn_1_1887C8, (void*)fn_1_21DE10,
                lbl_1_data_316CC, 0x14, (void*)fn_1_21DC1C, 0, (void*)fn_1_21DE64,
                0, 0);
    FIRE_META_RETURN(v, out)
}
