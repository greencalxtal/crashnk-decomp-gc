// REL unit .text 0x20BA24..0x20BB78: vvEnvTextureContainer_getMetaObject (lazy meta class registration).
#include "rel/vv_particle.h"

extern "C" {
void igTextureCubeAttr_getMetaObject();
void fn_1_20BBCC();
void fn_1_20BB78();
void fn_1_20B7CC();
void fn_1_X0020BBDC();
extern char lbl_1_data_2E7E0[];
extern char lbl_1_data_2E7D8[];
extern u8 lbl_1_bss_5C6B0[];
}

// Meta registry of this TU: flag +0x331, static local guard +0x332, slots after.
struct Pool5C6B0 {
    u8 pad0[0x331];
    u8 flag;  // 0x331
    s8 guard;  // 0x332
};

extern "C" void vvEnvTextureContainer_getMetaObject(Ref* out) {
    Pool5C6B0* b = (Pool5C6B0*)lbl_1_bss_5C6B0;
    if (b->guard == 0) {
        b->flag = 0;
        b->guard = 1;
    }
    if (b->flag == 0) b->flag = 1;
    Ref r = fn_80057240(0, lbl_1_bss_5C6B0 + 0x37C, (void*)igTextureCubeAttr_getMetaObject, (void*)fn_1_20BBCC, (void*)fn_1_20BB78,
                        lbl_1_data_2E7E0, 0x74, (void*)fn_1_20B7CC, 0, (void*)fn_1_X0020BBDC, 0, (void*)lbl_1_data_2E7D8);
    *out = r;
}
