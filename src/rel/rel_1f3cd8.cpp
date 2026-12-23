// REL unit .text 0x1F3CD8..0x1F3E2C: vvFireWork_getMetaObject.
// Stack arguments: create fn_1_1F3C48, unused 0, init fn_1_X001F3E80, unused 0,
// fields table lbl_1_data_2BBB0.
#include "rel/vv_fire.h"

extern "C" {
void fn_1_1F3C48();
void fn_1_X001F3E80();
void fn_1_1F3E2C();
extern char lbl_1_data_2BBB0[];
extern char lbl_1_data_2BBBC[];
}

extern "C" void vvFireWork_getMetaObject(FRt** out) {
    FRt* v[2];
    FireBss* b = &lbl_1_bss_59828;
    fireOnce(b);
    fn_80057240_out(&v[0], 0, &b->work, (void*)fn_80058D54, (void*)fn_1_17D784, (void*)fn_1_1F3E2C,
                lbl_1_data_2BBBC, 0x10, (void*)fn_1_1F3C48, 0, (void*)fn_1_X001F3E80, 0,
                lbl_1_data_2BBB0);
    FIRE_META_RETURN(v, out)
}
