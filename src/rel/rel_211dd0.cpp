// REL unit .text 0x211DD0..0x211F14: igGamecubeStreamingSource_getMetaObject.
// Builds the class meta object once through fn_80057240 and hands back a
// counted reference.
#include "rel/vv_volume.h"

extern "C" {
void igStreamingSource_getMetaObject(Ref* out);
void fn_1_211F14();
void fn_1_20FFCC();
void fn_1_211C74();
extern char lbl_1_data_2FBE8[];
}

#pragma opt_propagation off
extern "C" void igGamecubeStreamingSource_getMetaObject(Ref* out) {
    Pool5D288* pool = &lbl_1_bss_5D288;
    volumeOnce(pool);
    Ref b = fn_80057240(0, &pool->gcStreamingSource, (void*)igStreamingSource_getMetaObject, (void*)fn_1_211F14,
                        (void*)fn_1_20FFCC, lbl_1_data_2FBE8, 0x28, (void*)fn_1_211C74, 0, 0, 0,
                        0);
    *out = b;
}
