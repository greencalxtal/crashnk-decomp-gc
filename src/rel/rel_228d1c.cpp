// REL unit .text 0x228D1C..0x228E70: vvSmartParticleArray_getMetaObject.
#include "rel/vv_particle.h"

extern "C" {
void igParticleArray_getMetaObject(Ref* out);
void fn_1_1F2FD8();
void fn_1_228B0C();
void fn_1_228E70();
void fn_1_228EC4(void* meta);
extern char lbl_1_data_32A30[];
extern char lbl_1_data_32A38[];
}

extern "C" void vvSmartParticleArray_getMetaObject(Ref* out) {
    metaOnce(&lbl_1_bss_5F900);
    Ref b = fn_80057240(0, (void*)&lbl_1_bss_5F900.slots[0], (void*)igParticleArray_getMetaObject,
                        (void*)fn_1_1F2FD8, (void*)fn_1_228E70, lbl_1_data_32A38, 0x6C,
                        (void*)fn_1_228B0C, 0, (void*)fn_1_228EC4, 0, (void*)lbl_1_data_32A30);
    *out = b;
}
