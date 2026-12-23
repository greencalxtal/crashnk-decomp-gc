// REL unit .text 0x210470..0x2105C4: igStreamingQueue_getMetaObject.
// Builds the class meta object once through fn_80057240 and hands back a
// counted reference.
#include "rel/vv_volume.h"

extern "C" {
void fn_80058D54(Ref* out);
void fn_1_17D784();
void fn_1_2105C4();
void fn_1_210354();
void fn_1_210618();
extern char lbl_1_data_2F45C[];
extern char lbl_1_data_2F454[];
}

#pragma opt_propagation off
extern "C" void igStreamingQueue_getMetaObject(Ref* out) {
    Pool5D288* pool = &lbl_1_bss_5D288;
    volumeOnce(pool);
    Ref b = fn_80057240(0, &pool->streamingQueue, (void*)fn_80058D54, (void*)fn_1_17D784,
                        (void*)fn_1_2105C4, lbl_1_data_2F45C, 0x1C, (void*)fn_1_210354, 0, (void*)fn_1_210618, 0,
                        (void*)lbl_1_data_2F454);
    *out = b;
}
