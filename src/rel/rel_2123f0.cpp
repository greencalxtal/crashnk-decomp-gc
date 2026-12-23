// main_rel unit .text 0x2123F0-0x212544
// Names are placeholders: only offsets, symbols and callees are verified from retail.
#include "rel/vv_volume.h"

extern "C" {
void igSource_getMetaObject(Ref* out);
void fn_1_212544();
void fn_1_211054();
void fn_1_21225C();
void fn_1_212554();
extern char lbl_1_data_2FD10[];
extern char lbl_1_data_2FD08[];
}

#pragma opt_propagation off
extern "C" void igGamecubeSource_getMetaObject(Ref* out) {
    Pool5D288* pool = &lbl_1_bss_5D288;
    volumeOnce(pool);
    Ref b = fn_80057240(0, &pool->source, (void*)igSource_getMetaObject, (void*)fn_1_212544,
                        (void*)fn_1_211054, lbl_1_data_2FD10, 0x58, (void*)fn_1_21225C, 0, (void*)fn_1_212554, 0,
                        (void*)lbl_1_data_2FD08);
    *out = b;
}
