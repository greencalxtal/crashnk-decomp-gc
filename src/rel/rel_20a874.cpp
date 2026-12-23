// REL unit: vvEnvMapShader_getMetaObject, the meta object accessor (parent igSimpleShader).
#define VV_FIND_ONE_ARG
#include "rel/vv_scene.h"

struct Pool_20a874 {
    u8 pad0[0x331];
    u8 flag;    // 0x331
    s8 guard;   // 0x332
    u8 pad333[0x344 - 0x333];
    u32 slot;   // 0x344
};

extern "C" {
extern Pool_20a874 lbl_1_bss_5C6B0;
void igSimpleShader_getMetaObject(Ref* out);
void fn_1_20AA1C();
void fn_1_20A9C8();
void fn_1_X0020AA2C();
void fn_1_20AC00();
extern char lbl_1_data_2E628[];
extern char lbl_1_data_2E618[];
}

#pragma opt_propagation off
extern "C" void vvEnvMapShader_getMetaObject(Ref* out) {
    Pool_20a874* pool = &lbl_1_bss_5C6B0;
    if (pool->guard == 0) {
        pool->flag = 0;
        pool->guard = 1;
    }
    if (pool->flag == 0) pool->flag = 1;
    Ref r = fn_80057240(1, &pool->slot, (void*)igSimpleShader_getMetaObject, (void*)fn_1_20AA1C,
                        (void*)fn_1_20A9C8, lbl_1_data_2E628, 0x40, 0, 0, (void*)fn_1_X0020AA2C, (void*)fn_1_20AC00, lbl_1_data_2E618);
    *out = r;
}
