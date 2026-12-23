// REL unit .text 0x1DF1D4..0x1DF330: vvAlphaController2 meta object accessor, parent igGroup.
#define VV_FIND_ONE_ARG
#include "rel/vv_particle.h"

struct Pool54E00 {
    u8 pad0[0x2E9];
    u8 flag;    // 0x2E9
    s8 guard;   // 0x2EA
    u8 pad2EB[0x330 - 0x2EB];
    u32 slot;   // 0x330
};

extern "C" {
extern Pool54E00 lbl_1_bss_54E00;
void igGroup_getMetaObject(Ref* out);
void fn_1_E9364();
void fn_1_1DF330();
void fn_1_1DEEE4();
void fn_1_1DF384();
void fn_1_1DF634();
extern char lbl_1_data_28B28[];
extern char lbl_1_data_28B14[];
}

static inline void regOnce(Pool54E00* b) {
    if (b->guard == 0) {
        b->flag = 0;
        b->guard = 1;
    }
    if (b->flag == 0) b->flag = 1;
}

#pragma opt_propagation off
extern "C" void vvAlphaController2_getMetaObject(Ref* out) {
    Pool54E00* pool = &lbl_1_bss_54E00;
    regOnce(pool);
    Ref r = fn_80057240(0, &pool->slot, (void*)igGroup_getMetaObject, (void*)fn_1_E9364, (void*)fn_1_1DF330,
                        lbl_1_data_28B28, 0x58, (void*)fn_1_1DEEE4, 0, (void*)fn_1_1DF384, (void*)fn_1_1DF634, lbl_1_data_28B14);
    *out = r;
}
