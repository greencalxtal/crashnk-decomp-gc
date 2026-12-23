// REL unit .text 0x203024..0x203170: vvSmokeGenSimple2List_getMetaObject.
#include "rel/vv_smoke.h"

extern "C" {
void igNonRefCountedObjectList_getMetaObject(Ref* out);
void fn_1_1FA95C();
void fn_1_203170();
void fn_1_202F64();
extern char lbl_1_data_2D780[];
extern char lbl_1_data_2D788[];
}

#pragma opt_propagation off
extern "C" void vvSmokeGenSimple2List_getMetaObject(Ref* out) {
    PoolSmoke* pool = &lbl_1_bss_5BA08;
    smokeOnce(pool);
    Ref r = fn_80057240(0, &pool->listSlot, (void*)igNonRefCountedObjectList_getMetaObject, (void*)fn_1_1FA95C,
                        (void*)fn_1_203170, lbl_1_data_2D788, 0x14, (void*)fn_1_202F64, 0, 0, 0,
                        (void*)lbl_1_data_2D780);
    *out = r;
}
