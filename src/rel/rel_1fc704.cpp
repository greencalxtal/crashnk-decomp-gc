// REL unit .text 0x1FC704..0x1FC850: vvHHTABAttr_getMetaObject.
#include "rel/vv_fire.h"

extern "C" {
void igVisualAttribute_getMetaObject();
void fn_1_1E6BB4();
void fn_1_1FC850();
void fn_1_1FC65C();
void fn_1_1FC8A4();
extern char lbl_1_data_2CC3C[];
}

struct HHBss {
    u8 pad0[0x325];
    u8 flag;       // 0x325
    s8 guard;      // 0x326
    u8 pad327[0x3DC - 0x327];
    FRt* meta;     // 0x3DC
};
extern "C" HHBss lbl_1_bss_5A5B8;

extern "C" void vvHHTABAttr_getMetaObject(FRt** out) {
    FRt* v[2];
    HHBss* b = &lbl_1_bss_5A5B8;
    if (b->guard == 0) {
        b->flag = 0;
        b->guard = 1;
    }
    if (b->flag == 0) b->flag = 1;
    fn_80057240_out(&v[0], 0, &b->meta, (void*)igVisualAttribute_getMetaObject, (void*)fn_1_1E6BB4, (void*)fn_1_1FC850,
                lbl_1_data_2CC3C, 0x10, (void*)fn_1_1FC65C, 0, (void*)fn_1_1FC8A4,
                0, 0);
    FIRE_META_RETURN(v, out)
}
