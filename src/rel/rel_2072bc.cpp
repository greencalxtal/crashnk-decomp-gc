// REL unit .text 0x2072BC..0x207408: fn_1_2072BC, the meta object accessor.
#include "rel/vv_weld.h"

extern "C" {
void vvAnimSprite2_getMetaObject(Ref* out);
void fn_1_20745C();
void fn_1_207408();
void fn_1_207118();
void fn_1_20746C();
extern char lbl_1_data_2E018[];
}

#pragma opt_propagation off
extern "C" void fn_1_2072BC(Ref* out) {
    PoolWeld* pool = &lbl_1_bss_5BE28;
    weldOnce(pool);
    Ref r = fn_80057240(0, &pool->spriteSlot, (void*)vvAnimSprite2_getMetaObject, (void*)fn_1_20745C,
                        (void*)fn_1_207408, lbl_1_data_2E018, 0x44, (void*)fn_1_207118, 0,
                        0, (void*)fn_1_20746C, 0);
    *out = r;
}
