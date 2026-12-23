// REL unit .text 0x1F2A74..0x1F2BB8: vvParticleAttr_getMetaObject.
// Builds the class meta object once through fn_80057240 and hands back a
// counted reference.
#include "rel/vv_fire.h"

extern "C" {
void igParticleAttr_getMetaObject();
void fn_1_1F2C0C();
void fn_1_1F2BB8();
void fn_1_1F295C();
extern char lbl_1_data_2B810[];
}

extern "C" void vvParticleAttr_getMetaObject(FRt** out) {
    FRt* v[2];
    FireBss* b = &lbl_1_bss_59828;
    fireOnce(b);
    fn_80057240_out(&v[0], 0, &b->slot18C, (void*)igParticleAttr_getMetaObject, (void*)fn_1_1F2C0C, (void*)fn_1_1F2BB8,
                lbl_1_data_2B810, 0x30, (void*)fn_1_1F295C, 0, 0, 0, 0);
    FIRE_META_RETURN(v, out)
}
