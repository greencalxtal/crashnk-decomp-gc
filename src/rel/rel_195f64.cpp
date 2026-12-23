// REL unit .text 0x195F64..0x1960B8: fn_1_195F64, meta registration of the class in the 0x480 slot.
#include "rel/vv_fire.h"

struct Bss49DC8 {
    u8 pad0[0x1E9];
    u8 flag;        // 0x1E9
    s8 guard;       // 0x1EA
    u8 pad1EB[0x480 - 0x1EB];
    FRt* slot480;   // 0x480
};
extern "C" Bss49DC8 lbl_1_bss_49DC8;

extern "C" {
void fn_1_195E80();
void fn_1_1960B8();
void fn_1_19610C();
extern char lbl_1_data_20F6C[];
extern char lbl_1_data_20F74[];
}

extern "C" void fn_1_195F64(FRt** out) {
    Bss49DC8* b = &lbl_1_bss_49DC8;
    if (b->guard == 0) {
        b->flag = 0;
        b->guard = 1;
    }
    if (b->flag == 0) b->flag = 1;
    FRt* v[2];
    fn_80057240(&v[0], 0, &b->slot480, (void*)fn_80058D54, (void*)fn_1_17D784, (void*)fn_1_1960B8,
                lbl_1_data_20F74, 0xC, (void*)fn_1_195E80, 0, (void*)fn_1_19610C, 0, lbl_1_data_20F6C);
    FIRE_META_RETURN(v, out)
}
