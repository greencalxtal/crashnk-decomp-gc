// REL unit: fn_1_22C484.
#include "rel/vv_light.h"

extern "C" {
void igLightStateSet_getMetaObject(Ref* out);
void fn_1_22C190();
void fn_1_22C5C8();
void fn_1_22C24C();
extern char lbl_1_data_330FC[];

}

extern "C" void fn_1_22C484(Ref* out) {
    Pool604D8* pool = &lbl_1_bss_604D8;
    metaOnce604D8(pool);
    Ref b = fn_80057240(0, (void*)&pool->slots[5], (void*)igLightStateSet_getMetaObject,
                        (void*)fn_1_22C190, (void*)fn_1_22C5C8, lbl_1_data_330FC, 0x24,
                        (void*)fn_1_22C24C, 0, 0, 0, 0);
    *out = b;
}
