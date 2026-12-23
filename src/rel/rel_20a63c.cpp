// REL unit: vvEnvMapSwitchOffGroup_getMetaObject, the meta object accessor (parent igGroup).
#define VV_FIND_ONE_ARG
#include "rel/vv_scene.h"

struct Pool_20a63c {
    u8 pad0[0x331];
    u8 flag;    // 0x331
    s8 guard;   // 0x332
    u8 pad333[0x340 - 0x333];
    u32 slot;   // 0x340
};

extern "C" {
extern Pool_20a63c lbl_1_bss_5C6B0;
void igGroup_getMetaObject(Ref* out);
void fn_1_E9364();
void fn_1_20A790();
void fn_1_20A460();
void fn_1_20A7E4();
void fn_1_20A80C();
extern char lbl_1_data_2E600[];
}

#pragma opt_propagation off
extern "C" void vvEnvMapSwitchOffGroup_getMetaObject(Ref* out) {
    Pool_20a63c* pool = &lbl_1_bss_5C6B0;
    if (pool->guard == 0) {
        pool->flag = 0;
        pool->guard = 1;
    }
    if (pool->flag == 0) pool->flag = 1;
    Ref r = fn_80057240(0, &pool->slot, (void*)igGroup_getMetaObject, (void*)fn_1_E9364,
                        (void*)fn_1_20A790, lbl_1_data_2E600, 0x20, (void*)fn_1_20A460, 0, (void*)fn_1_20A7E4, (void*)fn_1_20A80C, 0);
    *out = r;
}
