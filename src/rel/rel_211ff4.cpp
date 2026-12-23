// main_rel unit .text 0x211FF4-0x212140
// Names are placeholders: only offsets, symbols and callees are verified from retail.
#include "rel/vv_volume.h"

extern "C" {
void fn_80058D54(Ref* out);
void fn_1_17D784();
void fn_1_212140();
void fn_1_211F64();
void fn_1_212194();
extern char lbl_1_data_2FC04[];
}

#pragma opt_propagation off
extern "C" void igGamecubeWaveformData_getMetaObject(Ref* out) {
    Pool5D288* pool = &lbl_1_bss_5D288;
    volumeOnce(pool);
    Ref b = fn_80057240(0, &pool->waveformData, (void*)fn_80058D54, (void*)fn_1_17D784,
                        (void*)fn_1_212140, lbl_1_data_2FC04, 0x60, (void*)fn_1_211F64, 0, (void*)fn_1_212194, 0,
                        0);
    *out = b;
}
