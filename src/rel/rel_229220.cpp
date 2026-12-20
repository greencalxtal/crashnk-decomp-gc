// REL unit .text 0x229220..0x229374: vvTexturedParticleArray_getMetaObject.
#include "rel/vv_particle.h"

extern "C" {
void igParticleArray_getMetaObject(Ref* out);
void fn_1_1F2FD8();
void fn_1_228FE4();
void fn_1_229374();
void fn_1_2293C8(void* meta);
extern char lbl_1_data_32B1C[];
extern char lbl_1_data_32B24[];
}

extern "C" void vvTexturedParticleArray_getMetaObject(Ref* out) {
    metaOnce(&lbl_1_bss_5F900);
    Ref b = fn_80057240(0, (void*)&lbl_1_bss_5F900.slots[4], (void*)igParticleArray_getMetaObject,
                        (void*)fn_1_1F2FD8, (void*)fn_1_229374, lbl_1_data_32B24, 0x58,
                        (void*)fn_1_228FE4, 0, (void*)fn_1_2293C8, 0, (void*)lbl_1_data_32B1C);
    *out = b;
}
