// REL unit: vvILightStateSet_getMetaObject.
#include "rel/vv_light.h"

extern "C" {
void vvInstancedNode_getMetaObject(Ref* out);
void fn_1_20DF20();
void fn_1_22BC54();
void fn_1_22B9C0();
void fn_1_X0022BCA8();
extern char lbl_1_data_33098[];

}

extern "C" void vvILightStateSet_getMetaObject(Ref* out) {
    Pool604D8* pool = &lbl_1_bss_604D8;
    metaOnce604D8(pool);
    Ref b = fn_80057240(0, (void*)&pool->slots[0], (void*)vvInstancedNode_getMetaObject,
                        (void*)fn_1_20DF20, (void*)fn_1_22BC54, lbl_1_data_33098, 0x38,
                        (void*)fn_1_22B9C0, 0, (void*)fn_1_X0022BCA8, 0, 0);
    *out = b;
}
