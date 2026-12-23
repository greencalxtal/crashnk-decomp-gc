// REL unit .text 0x21D68C..0x21D7D8: fn_1_21D68C.
// Builds the class meta object once through fn_80057240 and hands back a
// counted reference.
#include "rel/vv_arc.h"

extern "C" {
void fn_1_21D5E4();
void fn_1_21D82C();
void fn_1_21D7D8();
void fn_1_1887C8();
void igDataList_getMetaObject();
extern char lbl_1_data_31664[];
}

extern "C" void fn_1_21D68C(FRt** out) {
    FRt* v[2];
    ArcBss* b = &lbl_1_bss_5E020;
    arcOnce(b);
    fn_80057240_out(&v[0], 0, &b->list52C, (void*)igDataList_getMetaObject, (void*)fn_1_1887C8, (void*)fn_1_21D7D8,
                lbl_1_data_31664, 0x14, (void*)fn_1_21D5E4, 0, (void*)fn_1_21D82C,
                0, 0);
    FIRE_META_RETURN(v, out)
}
