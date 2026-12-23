// REL unit .text 0x21E2A8..0x21E3F4: fn_1_21E2A8.
// Builds the class meta object once through fn_80057240 and hands back a
// counted reference.
#include "rel/vv_arc.h"

extern "C" {
void fn_1_21E218();
void fn_1_21E448();
void fn_1_21E3F4();
extern char lbl_1_data_31784[];
}

extern "C" void fn_1_21E2A8(FRt** out) {
    FRt* v[2];
    ArcBss* b = &lbl_1_bss_5E020;
    arcOnce(b);
    fn_80057240_out(&v[0], 0, &b->obj564, (void*)fn_80058D54, (void*)fn_1_17D784, (void*)fn_1_21E3F4,
                lbl_1_data_31784, 0x14, (void*)fn_1_21E218, 0, (void*)fn_1_21E448,
                0, 0);
    FIRE_META_RETURN(v, out)
}
