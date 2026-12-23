// REL unit .text 0x2067BC..0x206918: vvWeldSparks_getMetaObject, the meta object accessor.
#include "rel/vv_weld.h"

extern "C" {
void igNode_getMetaObject(Ref* out);
void fn_1_17B5B0();
void fn_1_206918();
void fn_1_20660C();
void fn_1_20696C();
void fn_1_206B80();
extern char lbl_1_data_2DD40[];
extern char lbl_1_data_2DD38[];
}

#pragma opt_propagation off
extern "C" void vvWeldSparks_getMetaObject(Ref* out) {
    PoolWeld* pool = &lbl_1_bss_5BE28;
    weldOnce(pool);
    Ref r = fn_80057240(0, &pool->sparksSlot, (void*)igNode_getMetaObject, (void*)fn_1_17B5B0,
                        (void*)fn_1_206918, lbl_1_data_2DD40, 0xA8, (void*)fn_1_20660C, 0,
                        (void*)fn_1_20696C, (void*)fn_1_206B80, (void*)lbl_1_data_2DD38);
    *out = r;
}
