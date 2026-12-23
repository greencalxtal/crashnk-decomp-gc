// REL unit .text 0x1DECE8..0x1DEE34: igMaterialAttrList meta object accessor, parent igObjectList.
#define VV_FIND_ONE_ARG
#include "rel/vv_particle.h"

struct Pool54E00 {
    u8 pad0[0x2E9];
    u8 flag;    // 0x2E9
    s8 guard;   // 0x2EA
    u8 pad2EB[0x320 - 0x2EB];
    u32 slot;   // 0x320
};

extern "C" {
extern Pool54E00 lbl_1_bss_54E00;
void igObjectList_getMetaObject(Ref* out);
void fn_1_17B238();
void fn_1_1DEE34();
void fn_1_1DEC28();
extern char lbl_1_data_28AA8[];
extern char lbl_1_data_28AA0[];
}

static inline void regOnce(Pool54E00* b) {
    if (b->guard == 0) {
        b->flag = 0;
        b->guard = 1;
    }
    if (b->flag == 0) b->flag = 1;
}

#pragma opt_propagation off
extern "C" void igMaterialAttrList_getMetaObject(Ref* out) {
    Pool54E00* pool = &lbl_1_bss_54E00;
    regOnce(pool);
    Ref r = fn_80057240(0, &pool->slot, (void*)igObjectList_getMetaObject, (void*)fn_1_17B238, (void*)fn_1_1DEE34,
                        lbl_1_data_28AA8, 0x14, (void*)fn_1_1DEC28, 0, 0, 0, lbl_1_data_28AA0);
    *out = r;
}
