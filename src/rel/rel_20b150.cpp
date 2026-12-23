// REL unit .text 0x20B150..0x20B2AC: vvGCEnvMapShader_getMetaObject (lazy meta class registration).
#include "rel/vv_particle.h"

extern "C" {
void vvEnvMapShader_getMetaObject();
void fn_1_20B2AC();
void fn_1_20ABB4();
void fn_1_20AC40();
void fn_1_X0020B2BC();
void fn_1_20B41C();
extern char lbl_1_data_2E6AC[];
extern char lbl_1_data_2E6A0[];
extern u8 lbl_1_bss_5C6B0[];
}

// Meta registry of this TU: flag +0x331, static local guard +0x332, slots after.
struct Pool5C6B0 {
    u8 pad0[0x331];
    u8 flag;  // 0x331
    s8 guard;  // 0x332
};

extern "C" void vvGCEnvMapShader_getMetaObject(Ref* out) {
    Pool5C6B0* b = (Pool5C6B0*)lbl_1_bss_5C6B0;
    if (b->guard == 0) {
        b->flag = 0;
        b->guard = 1;
    }
    if (b->flag == 0) b->flag = 1;
    Ref r = fn_80057240(0, lbl_1_bss_5C6B0 + 0x358, (void*)vvEnvMapShader_getMetaObject, (void*)fn_1_20B2AC, (void*)fn_1_20ABB4,
                        lbl_1_data_2E6AC, 0x50, (void*)fn_1_20AC40, 0, (void*)fn_1_X0020B2BC, (void*)fn_1_20B41C, (void*)lbl_1_data_2E6A0);
    *out = r;
}
