// REL unit .text 0x211490..0x2115DC: igAudio2Context_getMetaObject.
// Builds the class meta object once through fn_80057240 and hands back a
// counted reference.
#include "rel/vv_volume.h"

extern "C" {
void fn_80058D54();
void fn_1_17D784();
void fn_1_2115DC();
void fn_1_211630();
extern char lbl_1_data_2FA70[];
extern char lbl_1_data_2FA54[];
}

#pragma opt_propagation off
extern "C" void igAudio2Context_getMetaObject(Ref* out) {
    Pool5D288* pool = &lbl_1_bss_5D288;
    volumeOnce(pool);
    Ref b = fn_80057240(1, &pool->audioContextMeta, (void*)fn_80058D54, (void*)fn_1_17D784,
                        (void*)fn_1_2115DC, lbl_1_data_2FA70, 0x28, 0, 0, (void*)fn_1_211630, 0,
                        (void*)lbl_1_data_2FA54);
    *out = b;
}
