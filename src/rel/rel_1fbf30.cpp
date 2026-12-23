// REL unit .text 0x1FBF30..0x1FC08C: vvHHSprites_getMetaObject.
#include "rel/vv_fire.h"

extern "C" {
void igGroup_getMetaObject();
void fn_1_E9364();
void fn_1_1FC08C();
void fn_1_1FBB3C();
void fn_1_1FC0E0();
void fn_1_1FC61C();
extern char lbl_1_data_2C8A0[];
extern char lbl_1_data_2C8C8[];
}

struct HHBss {
    u8 pad0[0x325];
    u8 flag;       // 0x325
    s8 guard;      // 0x326
    u8 pad327[0x370 - 0x327];
    FRt* meta;     // 0x370
};
extern "C" HHBss lbl_1_bss_5A5B8;

extern "C" void vvHHSprites_getMetaObject(FRt** out) {
    FRt* v[2];
    HHBss* b = &lbl_1_bss_5A5B8;
    if (b->guard == 0) {
        b->flag = 0;
        b->guard = 1;
    }
    if (b->flag == 0) b->flag = 1;
    fn_80057240_out(&v[0], 0, &b->meta, (void*)igGroup_getMetaObject, (void*)fn_1_E9364, (void*)fn_1_1FC08C,
                lbl_1_data_2C8C8, 0x88, (void*)fn_1_1FBB3C, 0, (void*)fn_1_1FC0E0,
                (void*)fn_1_1FC61C, lbl_1_data_2C8A0);
    FIRE_META_RETURN(v, out)
}
