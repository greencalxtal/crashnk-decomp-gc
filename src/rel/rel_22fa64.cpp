// main_rel unit .text 0x22FA64-0x22FBA8: vvStencilShadowVolume meta object.

#include "rel/vv_particle.h"

struct Pool60B18 {
    u8 pad0[0x325];
    u8 flag;       // 0x325
    s8 guard;      // 0x326
    u8 pad327;
    u32 shader;    // 0x328
    u32 volume;    // 0x32C
};
extern "C" Pool60B18 lbl_1_bss_60B18;

static inline void shadowOnce(Pool60B18* b) {
    if (b->guard == 0) {
        b->flag = 0;
        b->guard = 1;
    }
    if (b->flag == 0) b->flag = 1;
}

extern "C" {
void igGroup_getMetaObject(Ref* out);
void fn_1_E9364();
void fn_1_22FBA8();
void fn_1_22F888();
extern char lbl_1_data_33C38[];
}

#pragma opt_propagation off
extern "C" void vvStencilShadowVolume_getMetaObject(Ref* out) {
    Pool60B18* pool = &lbl_1_bss_60B18;
    shadowOnce(pool);
    Ref b = fn_80057240(0, &pool->volume, (void*)igGroup_getMetaObject, (void*)fn_1_E9364,
                        (void*)fn_1_22FBA8, lbl_1_data_33C38, 0x20, (void*)fn_1_22F888, 0, 0, 0, 0);
    *out = b;
}
#pragma opt_propagation reset
