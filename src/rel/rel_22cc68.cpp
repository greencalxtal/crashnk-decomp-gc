// REL unit: vvLightingInfo_getMetaObject.
#include "rel/vv_light.h"

extern "C" {
void igInfo_getMetaObject(Ref* out);
void fn_1_1803D8();
void fn_1_22CAAC();
void fn_1_22CDBC();
void fn_1_X0022CE10();
extern char lbl_1_data_331C4[];
extern char lbl_1_data_331B4[];
}

extern "C" void vvLightingInfo_getMetaObject(Ref* out) {
    Pool604D8* pool = &lbl_1_bss_604D8;
    metaOnce604D8(pool);
    Ref b = fn_80057240(0, (void*)&pool->slots[12], (void*)igInfo_getMetaObject,
                        (void*)fn_1_1803D8, (void*)fn_1_22CDBC, lbl_1_data_331C4, 0x20,
                        (void*)fn_1_22CAAC, 0, (void*)fn_1_X0022CE10, 0, (void*)lbl_1_data_331B4);
    *out = b;
}
