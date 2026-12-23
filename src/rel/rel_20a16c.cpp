// REL unit: vvExportInfo_getMetaObject, the meta object accessor (parent igInfo).
#define VV_FIND_ONE_ARG
#include "rel/vv_scene.h"

struct Pool_20a16c {
    u8 pad0[0x91];
    u8 flag;    // 0x91
    s8 guard;   // 0x92
    u8 pad93[0x9C - 0x93];
    u32 slot;   // 0x9C
};

extern "C" {
extern Pool_20a16c lbl_1_bss_5C608;
void igInfo_getMetaObject(Ref* out);
void fn_1_1803D8();
void fn_1_20A2C0();
void fn_1_20A018();
void fn_1_20A314();
extern char lbl_1_data_2E528[];
extern char lbl_1_data_2E520[];
}

#pragma opt_propagation off
extern "C" void vvExportInfo_getMetaObject(Ref* out) {
    Pool_20a16c* pool = &lbl_1_bss_5C608;
    if (pool->guard == 0) {
        pool->flag = 0;
        pool->guard = 1;
    }
    if (pool->flag == 0) pool->flag = 1;
    Ref r = fn_80057240(0, &pool->slot, (void*)igInfo_getMetaObject, (void*)fn_1_1803D8,
                        (void*)fn_1_20A2C0, lbl_1_data_2E528, 0x18, (void*)fn_1_20A018, 0, (void*)fn_1_20A314, 0, lbl_1_data_2E520);
    *out = r;
}
