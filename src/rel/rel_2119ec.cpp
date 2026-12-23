// REL unit .text 0x2119EC..0x211B40: igGamecubeWaveFile_getMetaObject.
// Builds the class meta object once through fn_80057240 and hands back a
// counted reference.
#include "rel/vv_volume.h"

extern "C" {
void fn_80058D54();
void fn_1_17D784();
void fn_1_211B40();
void fn_1_211908();
void fn_1_211B94();
extern char lbl_1_data_2FB68[];
extern char lbl_1_data_2FB60[];
}

#pragma opt_propagation off
extern "C" void igGamecubeWaveFile_getMetaObject(Ref* out) {
    Pool5D288* pool = &lbl_1_bss_5D288;
    volumeOnce(pool);
    Ref b = fn_80057240(0, &pool->waveFileMeta, (void*)fn_80058D54, (void*)fn_1_17D784,
                        (void*)fn_1_211B40, lbl_1_data_2FB68, 0x74, (void*)fn_1_211908, 0, (void*)fn_1_211B94, 0,
                        (void*)lbl_1_data_2FB60);
    *out = b;
}
