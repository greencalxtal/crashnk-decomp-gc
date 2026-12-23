// main_rel unit .text 0x22FDBC-0x22FF10
#include "rel/vv_particle.h"

// Meta registry of this TU: a static local with a guard.
struct Pool60B18 {
    u8 pad0[0x325];
    u8 flag;   // 0x325
    s8 guard;  // 0x326
    u8 pad327[0x330 - 0x327];
    Rt* slot;  // 0x330
};

extern "C" {
void vvStencilShadowShader_getMetaObject(Ref* out);
void fn_1_22FF10();
void fn_1_22F7FC();
void fn_1_22FBFC();
void fn_1_22FF20();
void fn_1_22FF74();
extern char lbl_1_data_33C50[];
extern Pool60B18 lbl_1_bss_60B18;
}

extern "C" void vvGCStencilShadowShader_getMetaObject(Ref* out) {
    Pool60B18* b = &lbl_1_bss_60B18;
    if (b->guard == 0) {
        b->flag = 0;
        b->guard = 1;
    }
    if (b->flag == 0) b->flag = 1;
    Ref r = fn_80057240(0, (void*)&b->slot, (void*)vvStencilShadowShader_getMetaObject,
                        (void*)fn_1_22FF10, (void*)fn_1_22F7FC, lbl_1_data_33C50, 0x34,
                        (void*)fn_1_22FBFC, 0, (void*)fn_1_22FF20, (void*)fn_1_22FF74, 0);
    *out = r;
}
