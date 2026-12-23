// REL unit .text 0x1DE8B8..0x1DEA14: vvAlphaController meta object accessor,
// parent igGroup.
#define VV_FIND_ONE_ARG
#include "rel/vv_scene.h"

struct Pool54E00 {
    u8 pad0[0x2E9];
    u8 flag;    // 0x2E9
    s8 guard;   // 0x2EA
    u8 pad2EB[0x304 - 0x2EB];
    u32 slot304;  // 0x304
};

extern "C" {
extern Pool54E00 lbl_1_bss_54E00;
void igGroup_getMetaObject(Ref* out);
void fn_1_E9364();
void fn_1_1DEA14();
s32 fn_1_1DE670();
void fn_1_1DEA68();
void fn_1_1DEBE8();
extern char lbl_1_data_289BC[];
extern char lbl_1_data_289C8[];
}

static inline void regOnce(Pool54E00* b) {
    if (b->guard == 0) {
        b->flag = 0;
        b->guard = 1;
    }
    if (b->flag == 0) b->flag = 1;
}

#pragma opt_propagation off
extern "C" void vvAlphaController_getMetaObject(Ref* out) {
    Pool54E00* pool = &lbl_1_bss_54E00;
    regOnce(pool);
    Ref r = fn_80057240(0, &pool->slot304, (void*)igGroup_getMetaObject, (void*)fn_1_E9364, (void*)fn_1_1DEA14,
                        lbl_1_data_289C8, 0x38, (void*)fn_1_1DE670, 0, (void*)fn_1_1DEA68, (void*)fn_1_1DEBE8,
                        lbl_1_data_289BC);
    *out = r;
}
