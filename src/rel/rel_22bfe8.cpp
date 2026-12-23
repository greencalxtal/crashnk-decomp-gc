// REL unit: vvLightStateSet_getMetaObject.
#include "rel/vv_light.h"

extern "C" {
void igLightStateSet_getMetaObject(Ref* out);
void fn_1_22C190();
void fn_1_22C13C();
void fn_1_22BDB0();
void fn_1_X0022C1A0();
void fn_1_22C22C();
extern char lbl_1_data_330DC[];

}

extern "C" void vvLightStateSet_getMetaObject(Ref* out) {
    Pool604D8* pool = &lbl_1_bss_604D8;
    metaOnce604D8(pool);
    Ref b = fn_80057240(0, (void*)&pool->slots[3], (void*)igLightStateSet_getMetaObject,
                        (void*)fn_1_22C190, (void*)fn_1_22C13C, lbl_1_data_330DC, 0x28,
                        (void*)fn_1_22BDB0, 0, (void*)fn_1_X0022C1A0, (void*)fn_1_22C22C, 0);
    *out = b;
}
