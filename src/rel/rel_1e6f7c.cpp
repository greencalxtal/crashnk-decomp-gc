// REL unit .text 0x1E6F7C..0x1E70D8: vvMotionBlurGeometry_getMetaObject.
#include "rel/vv_fire.h"

extern "C" {
void fn_80112058();
void fn_1_ECF20();
void fn_1_1E70D8();
void fn_1_1E6C78();
void fn_1_1E712C();
void fn_1_1E7228();
extern char lbl_1_data_2A10C[];
extern char lbl_1_data_2A104[];
}

struct MetaBss {
    u8 pad0[0x369];
    u8 flag;       // 0x369
    s8 guard;      // 0x36A
    u8 pad36B[0x44C - 0x36B];
    FRt* meta;     // 0x44C
};
extern "C" MetaBss lbl_1_bss_56258;

extern "C" void vvMotionBlurGeometry_getMetaObject(FRt** out) {
    FRt* v[2];
    MetaBss* b = &lbl_1_bss_56258;
    if (b->guard == 0) {
        b->flag = 0;
        b->guard = 1;
    }
    if (b->flag == 0) b->flag = 1;
    fn_80057240_out(&v[0], 0, &b->meta, (void*)fn_80112058, (void*)fn_1_ECF20, (void*)fn_1_1E70D8,
                lbl_1_data_2A10C, 0x58, (void*)fn_1_1E6C78, 0, (void*)fn_1_1E712C,
                (void*)fn_1_1E7228, lbl_1_data_2A104);
    FIRE_META_RETURN(v, out)
}
