// REL unit .text 0x210C30..0x210C8C: cached meta enum registration.
#include "rel/vv_volume.h"

extern "C" {
void* fn_80054328(void* a, void* b, void* c, int n);
extern void* lbl_1_bss_5D438;
}

extern "C" void* fn_1_210C30() {
    char* str = lbl_1_data_2F010;
    if (lbl_1_bss_5D438 == 0) {
        lbl_1_bss_5D438 = fn_80054328(str + 0x320, str + 0x544, str + 0x568, 9);
    }
    return lbl_1_bss_5D438;
}
