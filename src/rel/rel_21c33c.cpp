// REL unit: vvEArc_getMetaObject, the class meta object accessor.
#include "rel/vv_arc.h"

extern "C" {
void fn_1_21C23C();
void fn_1_21C4E4();
void fn_1_21C490();
extern char lbl_1_data_3131C[];
extern char lbl_1_data_31324[];
}

extern "C" void vvEArc_getMetaObject(FRt** out) {
    FRt* v[2];
    ArcBss* b = &lbl_1_bss_5E020;
    arcOnce(b);
    fn_80057240_out(&v[0], 0, (u8*)b + 0x48C, (void*)fn_80058D54, (void*)fn_1_17D784, (void*)fn_1_21C490,
                lbl_1_data_31324, 0x44, (void*)fn_1_21C23C, 0, (void*)fn_1_21C4E4, 0, lbl_1_data_3131C);
    FIRE_META_RETURN(v, out)
}
