// REL unit .text 0x1F2E38..0x1F2F84: vvParticleArray_getMetaObject.
// Builds the class meta object once through fn_80057240 and hands back a
// counted reference.
#include "rel/vv_fire.h"

extern "C" {
void igParticleArray_getMetaObject();
void fn_1_1F2FD8();
void fn_1_1F2F84();
void fn_1_1F2C5C();
void fn_1_X001F2FE8();
extern char lbl_1_data_2B820[];
}

extern "C" void vvParticleArray_getMetaObject(FRt** out) {
    FRt* v[2];
    FireBss* b = &lbl_1_bss_59828;
    fireOnce(b);
    fn_80057240_out(&v[0], 0, &b->slot190, (void*)igParticleArray_getMetaObject, (void*)fn_1_1F2FD8, (void*)fn_1_1F2F84,
                lbl_1_data_2B820, 0xF4, (void*)fn_1_1F2C5C, 0, (void*)fn_1_X001F2FE8, 0, 0);
    FIRE_META_RETURN(v, out)
}
