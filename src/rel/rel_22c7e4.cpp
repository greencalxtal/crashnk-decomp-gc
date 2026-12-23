// REL unit: vvLightingInfoManager_getMetaObject.
#include "rel/vv_light.h"

extern "C" {
void igInfoManager_getMetaObject(Ref* out);
void fn_1_19F144();
void fn_1_22C938();
void fn_1_22C65C();
void fn_1_X0022C98C();
extern char lbl_1_data_33114[];
extern char lbl_1_data_33108[];
}

extern "C" void vvLightingInfoManager_getMetaObject(Ref* out) {
    Pool604D8* pool = &lbl_1_bss_604D8;
    metaOnce604D8(pool);
    Ref b = fn_80057240(0, (void*)&pool->slots[7], (void*)igInfoManager_getMetaObject,
                        (void*)fn_1_19F144, (void*)fn_1_22C938, lbl_1_data_33114, 0x20,
                        (void*)fn_1_22C65C, 0, (void*)fn_1_X0022C98C, 0, (void*)lbl_1_data_33108);
    *out = b;
}
