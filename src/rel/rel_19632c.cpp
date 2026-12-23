// REL unit .text 0x19632C..0x196480: fn_1_19632C, meta registration of the class in the 0x488 slot.
#include "rel/vv_fire.h"

struct Bss49DC8 {
    u8 pad0[0x1E9];
    u8 flag;        // 0x1E9
    s8 guard;       // 0x1EA
    u8 pad1EB[0x488 - 0x1EB];
    FRt* slot488;   // 0x488
};
extern "C" Bss49DC8 lbl_1_bss_49DC8;

extern "C" {
void fn_1_1961D8();
void fn_1_1964D4();
void fn_1_196480();
void fn_1_1803D8();
void igInfo_getMetaObject();
extern char lbl_1_data_20F9C[];
extern char lbl_1_data_20FA4[];
}

extern "C" void fn_1_19632C(FRt** out) {
    Bss49DC8* b = &lbl_1_bss_49DC8;
    if (b->guard == 0) {
        b->flag = 0;
        b->guard = 1;
    }
    if (b->flag == 0) b->flag = 1;
    FRt* v[2];
    fn_80057240(&v[0], 0, &b->slot488, (void*)igInfo_getMetaObject, (void*)fn_1_1803D8, (void*)fn_1_196480,
                lbl_1_data_20FA4, 0x18, (void*)fn_1_1961D8, 0, (void*)fn_1_1964D4, 0, lbl_1_data_20F9C);
    FIRE_META_RETURN(v, out)
}
