// REL unit: vvTextElement_getMetaObject, the meta object accessor (parent igGeometryElement).
#define VV_FIND_ONE_ARG
#include "rel/vv_scene.h"

struct Pool_209c78 {
    u8 pad0[0x351];
    u8 flag;    // 0x351
    s8 guard;   // 0x352
    u8 pad353[0x37C - 0x353];
    u32 slot;   // 0x37C
};

extern "C" {
extern Pool_209c78 lbl_1_bss_5C268;
void igGeometryElement_getMetaObject(Ref* out);
void fn_1_19D954();
void fn_1_209DCC();
void fn_1_209AA4();
void fn_1_209E20();
extern char lbl_1_data_2E30C[];
extern char lbl_1_data_2E300[];
}

#pragma opt_propagation off
extern "C" void vvTextElement_getMetaObject(Ref* out) {
    Pool_209c78* pool = &lbl_1_bss_5C268;
    if (pool->guard == 0) {
        pool->flag = 0;
        pool->guard = 1;
    }
    if (pool->flag == 0) pool->flag = 1;
    Ref r = fn_80057240(0, &pool->slot, (void*)igGeometryElement_getMetaObject, (void*)fn_1_19D954,
                        (void*)fn_1_209DCC, lbl_1_data_2E30C, 0x44, (void*)fn_1_209AA4, 0, (void*)fn_1_209E20, 0, lbl_1_data_2E300);
    *out = r;
}
