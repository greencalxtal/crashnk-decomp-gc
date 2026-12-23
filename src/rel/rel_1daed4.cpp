// REL unit (VV rendering: meta-object registration fn_1_1DAED4).
// See include/rel/vv_smoke_ref.h.
#include "rel/vv_smoke_ref.h"

extern "C" {
extern u8 lbl_1_bss_53950[];
extern char lbl_1_data_28218[];
void igTimeTransform1_5_getMetaObject(Ref* out);
void fn_1_1DB07C();
void fn_1_1DB028();
void fn_1_1DAC78();
void fn_1_1DB08C();
void fn_1_1DB148();

void fn_1_1DAED4(Ref* out) {
    u8* b = lbl_1_bss_53950;
    if (*(s8*)(b + 0x249 + 1) == 0) {
        b[0x249] = 0;
        b[0x249 + 1] = 1;
    }
    if (b[0x249] == 0) b[0x249] = 1;
    Ref r = fn_80057240(0, b + 0x25C, (void*)igTimeTransform1_5_getMetaObject, (void*)fn_1_1DB07C, (void*)fn_1_1DB028, lbl_1_data_28218, 0x68,
                        (void*)fn_1_1DAC78, 0, (void*)fn_1_1DB08C, (void*)fn_1_1DB148, 0);
    *out = r;
}
}
