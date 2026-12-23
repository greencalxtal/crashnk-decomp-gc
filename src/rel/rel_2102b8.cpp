// REL unit .text 0x2102B8..0x210314: lazy enum lookup.
#define VV_FIND_ONE_ARG
#include "rel/vv_volume.h"

extern "C" {
void* fn_80054328(void* a, void* b, void* c, int n);
extern u32 lbl_1_bss_5D40C;
}

extern "C" u32 fn_1_2102B8() {
    char* str = lbl_1_data_2F010;
    if (lbl_1_bss_5D40C == 0) {
        lbl_1_bss_5D40C = (u32)fn_80054328(str + 0x320, str + 0x3CC, str + 0x3E4, 6);
    }
    return lbl_1_bss_5D40C;
}
