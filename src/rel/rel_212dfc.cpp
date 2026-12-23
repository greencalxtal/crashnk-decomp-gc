// main_rel unit .text 0x212DFC-0x212F50
// Names are placeholders: only offsets, symbols and callees are verified from retail.
#include "rel/vv_volume.h"

extern "C" {
void igAudio2Context_getMetaObject(Ref* out);
void fn_1_212F50();
void fn_1_21187C();
void fn_1_212B14();
void fn_1_212F60();
extern char lbl_1_data_2FE88[];
extern char lbl_1_data_2FE7C[];
}

#pragma opt_propagation off
extern "C" void igGamecubeAudio2Context_getMetaObject(Ref* out) {
    Pool5D288* pool = &lbl_1_bss_5D288;
    volumeOnce(pool);
    Ref b = fn_80057240(0, &pool->audioContext, (void*)igAudio2Context_getMetaObject, (void*)fn_1_212F50,
                        (void*)fn_1_21187C, lbl_1_data_2FE88, 0x411c, (void*)fn_1_212B14, 0, (void*)fn_1_212F60, 0,
                        (void*)lbl_1_data_2FE7C);
    *out = b;
}
