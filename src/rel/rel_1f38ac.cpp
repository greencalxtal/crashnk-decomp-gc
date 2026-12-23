// REL unit .text 0x1F38AC..0x1F3A08: vvFireComet_getMetaObject.
// Builds the class meta object once through fn_80057240 and hands back a
// counted reference. Stack arguments: create fn_1_1F37C8, unused 0, init
// fn_1_X001F3A5C, unused fn_1_1F3BE8, fields table lbl_1_data_2BA90.
#include "rel/vv_fire.h"

extern "C" {
void fn_1_1F37C8();
void fn_1_X001F3A5C();
void fn_1_1F3A08();
void fn_1_1F3BE8();
extern char lbl_1_data_2BA90[];
extern char lbl_1_data_2BAA0[];
}

extern "C" void vvFireComet_getMetaObject(FRt** out) {
    FRt* v[2];
    FireBss* b = &lbl_1_bss_59828;
    fireOnce(b);
    fn_80057240_out(&v[0], 0, &b->comet, (void*)fn_80058D54, (void*)fn_1_17D784, (void*)fn_1_1F3A08,
                lbl_1_data_2BAA0, 0x34, (void*)fn_1_1F37C8, 0, (void*)fn_1_X001F3A5C,
                (void*)fn_1_1F3BE8, lbl_1_data_2BA90);
    FIRE_META_RETURN(v, out)
}
