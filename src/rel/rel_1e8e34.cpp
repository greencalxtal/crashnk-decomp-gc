// REL unit .text 0x1E8E34..0x1E8F88: vvDBGeometryAttr_getMetaObject. Builds
// the class meta object once through fn_80057240 and hands back a counted
// reference.
#include "rel/vv_particle.h"

// lbl_1_bss_58628
struct Pool58628 {
    u8 pad0[0x319];
    u8 flag;    // 0x319
    s8 guard;   // 0x31A
    u8 pad31B[0x328 - 0x31B];
    u32 slot;   // 0x328 (retail lbl_1_bss_58950)
};

extern "C" {
extern Pool58628 lbl_1_bss_58628;
void igGeometryAttr1_5_getMetaObject(Ref* out);
void fn_1_1E8FDC();
void fn_1_1E8F88();
void fn_1_1E8FEC();
u32 fn_1_1E8BB8();
extern char lbl_1_data_2A498[];
extern char lbl_1_data_2A4A0[];
}

#pragma opt_propagation off
extern "C" void vvDBGeometryAttr_getMetaObject(Ref* out) {
    Pool58628* pool = &lbl_1_bss_58628;
    if (pool->guard == 0) {
        pool->flag = 0;
        pool->guard = 1;
    }
    if (pool->flag == 0) pool->flag = 1;
    Ref b = fn_80057240(0, &pool->slot, (void*)igGeometryAttr1_5_getMetaObject, (void*)fn_1_1E8FDC,
                        (void*)fn_1_1E8F88, lbl_1_data_2A4A0, 0x3C, (void*)fn_1_1E8BB8, 0, (void*)fn_1_1E8FEC, 0,
                        lbl_1_data_2A498);
    *out = b;
}
