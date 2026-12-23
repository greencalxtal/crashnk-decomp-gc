// REL unit .text 0x1E6A14..0x1E6B60: fn_1_1E6A14.
#include "rel/vv_fire.h"

extern "C" {
void igVisualAttribute_getMetaObject();
void fn_1_1E6BB4();
void fn_1_1E6B60();
void fn_1_1E696C();
void fn_1_1E6BC4();
extern char lbl_1_data_2A064[];
}

struct MetaBss {
    u8 pad0[0x369];
    u8 flag;       // 0x369
    s8 guard;      // 0x36A
    u8 pad36B[0x434 - 0x36B];
    FRt* meta;     // 0x434
};
extern "C" MetaBss lbl_1_bss_56258;

extern "C" void fn_1_1E6A14(FRt** out) {
    FRt* v[2];
    MetaBss* b = &lbl_1_bss_56258;
    if (b->guard == 0) {
        b->flag = 0;
        b->guard = 1;
    }
    if (b->flag == 0) b->flag = 1;
    fn_80057240_out(&v[0], 0, &b->meta, (void*)igVisualAttribute_getMetaObject, (void*)fn_1_1E6BB4, (void*)fn_1_1E6B60,
                lbl_1_data_2A064, 0x20, (void*)fn_1_1E696C, 0, (void*)fn_1_1E6BC4,
                0, 0);
    FIRE_META_RETURN(v, out)
}
