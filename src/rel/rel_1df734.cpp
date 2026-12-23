// REL unit .text 0x1DF734..0x1DF880: igAttrSetList meta object accessor, parent igObjectList.
#define VV_FIND_ONE_ARG
#include "rel/vv_particle.h"

struct Pool54E00 {
    u8 pad0[0x2E9];
    u8 flag;    // 0x2E9
    s8 guard;   // 0x2EA
    u8 pad2EB[0x364 - 0x2EB];
    u32 slot;   // 0x364
};

extern "C" {
extern Pool54E00 lbl_1_bss_54E00;
void igObjectList_getMetaObject(Ref* out);
void fn_1_17B238();
void fn_1_1DF880();
void fn_1_1DF674();
extern char lbl_1_data_28C84[];
extern char lbl_1_data_28C7C[];
}

static inline void regOnce(Pool54E00* b) {
    if (b->guard == 0) {
        b->flag = 0;
        b->guard = 1;
    }
    if (b->flag == 0) b->flag = 1;
}

#pragma opt_propagation off
extern "C" void igAttrSetList_getMetaObject(Ref* out) {
    Pool54E00* pool = &lbl_1_bss_54E00;
    regOnce(pool);
    Ref r = fn_80057240(0, &pool->slot, (void*)igObjectList_getMetaObject, (void*)fn_1_17B238, (void*)fn_1_1DF880,
                        lbl_1_data_28C84, 0x14, (void*)fn_1_1DF674, 0, 0, 0, lbl_1_data_28C7C);
    *out = r;
}
