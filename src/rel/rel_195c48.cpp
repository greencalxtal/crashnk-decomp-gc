// REL unit .text 0x195C48..0x195D94: fn_1_195C48, meta registration of the class in the 0x474 slot.
#include "rel/vv_fire.h"

struct Bss49DC8 {
    u8 pad0[0x1E9];
    u8 flag;        // 0x1E9
    s8 guard;       // 0x1EA
    u8 pad1EB[0x474 - 0x1EB];
    FRt* slot474;   // 0x474
};
extern "C" Bss49DC8 lbl_1_bss_49DC8;

extern "C" {
void fn_1_195B64();
void fn_1_195D94();
void fn_1_195DE8();
extern char lbl_1_data_20EE0[];
}

extern "C" void fn_1_195C48(FRt** out) {
    Bss49DC8* b = &lbl_1_bss_49DC8;
    if (b->guard == 0) {
        b->flag = 0;
        b->guard = 1;
    }
    if (b->flag == 0) b->flag = 1;
    FRt* v[2];
    fn_80057240(&v[0], 0, &b->slot474, (void*)fn_80058D54, (void*)fn_1_17D784, (void*)fn_1_195D94,
                lbl_1_data_20EE0, 0xC, (void*)fn_1_195B64, 0, (void*)fn_1_195DE8, 0, 0);
    FIRE_META_RETURN(v, out)
}
