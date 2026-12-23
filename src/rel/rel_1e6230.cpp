// REL unit .text 0x1E6230..0x1E6384: vvGc3rdBufferSystem_getMetaObject.
#include "rel/vv_fire.h"

extern "C" {
void vv3rdBufferSystem_getMetaObject();
void fn_1_1E6384();
void fn_1_1E5B9C();
void fn_1_1E5BE8();
void fn_1_1E6394();
extern char lbl_1_data_29E54[];
extern char lbl_1_data_29E18[];
}

struct MetaBss {
    u8 pad0[0x369];
    u8 flag;       // 0x369
    s8 guard;      // 0x36A
    u8 pad36B[0x3F4 - 0x36B];
    FRt* meta;     // 0x3F4
};
extern "C" MetaBss lbl_1_bss_56258;

extern "C" void vvGc3rdBufferSystem_getMetaObject(FRt** out) {
    FRt* v[2];
    MetaBss* b = &lbl_1_bss_56258;
    if (b->guard == 0) {
        b->flag = 0;
        b->guard = 1;
    }
    if (b->flag == 0) b->flag = 1;
    fn_80057240_out(&v[0], 0, &b->meta, (void*)vv3rdBufferSystem_getMetaObject, (void*)fn_1_1E6384, (void*)fn_1_1E5B9C,
                lbl_1_data_29E54, 0xB4, (void*)fn_1_1E5BE8, 0, (void*)fn_1_1E6394,
                0, lbl_1_data_29E18);
    FIRE_META_RETURN(v, out)
}
