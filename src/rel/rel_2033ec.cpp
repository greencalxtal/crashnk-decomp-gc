// REL unit .text 0x2033EC..0x203548: vvSmokeGenSimple2_getMetaObject.
#include "rel/vv_smoke.h"

extern "C" {
void igNode_getMetaObject(Ref* out);
void fn_1_17B5B0();
void fn_1_203548();
void fn_1_203204();
void fn_1_20359C();
void fn_1_20387C();
extern char lbl_1_data_2D7A0[];
extern char lbl_1_data_2D7AC[];
}

#pragma opt_propagation off
extern "C" void vvSmokeGenSimple2_getMetaObject(Ref* out) {
    PoolSmoke* pool = &lbl_1_bss_5BA08;
    smokeOnce(pool);
    Ref r = fn_80057240(0, &pool->genSlot, (void*)igNode_getMetaObject, (void*)fn_1_17B5B0,
                        (void*)fn_1_203548, lbl_1_data_2D7AC, 0x118, (void*)fn_1_203204, 0,
                        (void*)fn_1_20359C, (void*)fn_1_20387C, (void*)lbl_1_data_2D7A0);
    *out = r;
}
