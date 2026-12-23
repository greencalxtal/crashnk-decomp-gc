// REL unit .text 0x211124..0x211268: igListener_getMetaObject.
// Builds the class meta object once through fn_80057240 and hands back a
// counted reference.
#include "rel/vv_volume.h"

extern "C" {
void fn_80058D54();
void fn_1_17D784();
void fn_1_211268();
void fn_1_2112BC();
extern char lbl_1_data_2F8F4[];
}

#pragma opt_propagation off
extern "C" void igListener_getMetaObject(Ref* out) {
    Pool5D288* pool = &lbl_1_bss_5D288;
    volumeOnce(pool);
    Ref b = fn_80057240(1, &pool->listenerMeta, (void*)fn_80058D54, (void*)fn_1_17D784,
                        (void*)fn_1_211268, lbl_1_data_2F8F4, 0x64, 0, 0, (void*)fn_1_2112BC, 0,
                        0);
    *out = b;
}
