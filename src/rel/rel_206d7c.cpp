// REL unit .text 0x206D7C..0x206ED8: vvWeldSFX_getMetaObject, the meta object accessor.
#include "rel/vv_weld.h"

extern "C" {
void igGroup_getMetaObject(Ref* out);
void fn_1_E9364();
void fn_1_206ED8();
void fn_1_206BA0();
void fn_1_206F2C();
void fn_1_2070B8();
extern char lbl_1_data_2DF2C[];
extern char lbl_1_data_2DF20[];
}

#pragma opt_propagation off
extern "C" void vvWeldSFX_getMetaObject(Ref* out) {
    PoolWeld* pool = &lbl_1_bss_5BE28;
    weldOnce(pool);
    Ref r = fn_80057240(0, &pool->sfxSlot, (void*)igGroup_getMetaObject, (void*)fn_1_E9364,
                        (void*)fn_1_206ED8, lbl_1_data_2DF2C, 0x4C, (void*)fn_1_206BA0, 0,
                        (void*)fn_1_206F2C, (void*)fn_1_2070B8, (void*)lbl_1_data_2DF20);
    *out = r;
}
