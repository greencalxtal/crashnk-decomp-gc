// REL unit .text 0x201A5C..0x201BB0: vvExpSparksGen2_getMetaObject.
#include "rel/vv_fire.h"

extern "C" {
void vvSSSpriteGroup2_getMetaObject();
void fn_1_201C04();
void fn_1_201BB0();
void fn_1_2018F8();
void fn_1_X00201C14();
void fn_1_201E3C();
extern char lbl_1_data_2D460[];
}

struct ExpBss {
    u8 pad0[0x36D];
    u8 flag;       // 0x36D
    s8 guard;      // 0x36E
    u8 pad36F[0x388 - 0x36F];
    FRt* meta;     // 0x388 (retail lbl_1_bss_5B998)
};
extern "C" ExpBss lbl_1_bss_5B610;

extern "C" void vvExpSparksGen2_getMetaObject(FRt** out) {
    FRt* v[2];
    ExpBss* b = &lbl_1_bss_5B610;
    if (b->guard == 0) {
        b->flag = 0;
        b->guard = 1;
    }
    if (b->flag == 0) b->flag = 1;
    fn_80057240_out(&v[0], 0, &b->meta, (void*)vvSSSpriteGroup2_getMetaObject, (void*)fn_1_201C04, (void*)fn_1_201BB0,
                lbl_1_data_2D460, 0xAC, (void*)fn_1_2018F8, 0, (void*)fn_1_X00201C14,
                (void*)fn_1_201E3C, 0);
    FIRE_META_RETURN(v, out)
}
