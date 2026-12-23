// REL unit .text 0x1F33EC..0x1F3548: vvFireWorkSystem_getMetaObject.
// Builds the class meta object once through fn_80057240 and hands back a
// counted reference.
#include "rel/vv_fire.h"

extern "C" {
void igGroup_getMetaObject();
void fn_1_E9364();
void fn_1_1F3548();
void fn_1_1F31A4();
void fn_1_X001F359C();
void fn_1_1F3768();
extern char lbl_1_data_2B960[];
extern char lbl_1_data_2B958[];
}

extern "C" void vvFireWorkSystem_getMetaObject(FRt** out) {
    FRt* v[2];
    FireBss* b = &lbl_1_bss_59828;
    fireOnce(b);
    fn_80057240_out(&v[0], 0, &b->slot1C8, (void*)igGroup_getMetaObject, (void*)fn_1_E9364, (void*)fn_1_1F3548,
                lbl_1_data_2B960, 0x98, (void*)fn_1_1F31A4, 0, (void*)fn_1_X001F359C, (void*)fn_1_1F3768, lbl_1_data_2B958);
    FIRE_META_RETURN(v, out)
}
