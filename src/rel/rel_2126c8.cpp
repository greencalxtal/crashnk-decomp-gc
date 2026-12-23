// main_rel unit .text 0x2126C8-0x212814
// Names are placeholders: only offsets, symbols and callees are verified from retail.
#include "rel/vv_volume.h"

extern "C" {
void igListener_getMetaObject(Ref* out);
void fn_1_212814();
void fn_1_2113DC();
void fn_1_212614();
void fn_1_212824();
extern char lbl_1_data_2FD78[];
}

#pragma opt_propagation off
extern "C" void fn_1_2126C8(Ref* out) {
    Pool5D288* pool = &lbl_1_bss_5D288;
    volumeOnce(pool);
    Ref b = fn_80057240(0, &pool->listener, (void*)igListener_getMetaObject, (void*)fn_1_212814,
                        (void*)fn_1_2113DC, lbl_1_data_2FD78, 0x314, (void*)fn_1_212614, 0, (void*)fn_1_212824, 0,
                        0);
    *out = b;
}
