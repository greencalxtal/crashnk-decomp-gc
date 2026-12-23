// REL unit .text 0x2110A0..0x2110FC: cached meta enum registration.
#include "rel/vv_volume.h"

extern "C" {
void* fn_80054328(void* a, void* b, void* c, int n);
extern void* lbl_1_bss_5D474;
}

extern "C" void* fn_1_2110A0() {
    char* str = lbl_1_data_2F010;
    if (lbl_1_bss_5D474 == 0) {
        lbl_1_bss_5D474 = fn_80054328(str + 0x8D8, str + 0x898, str + 0x8B8, 8);
    }
    return lbl_1_bss_5D474;
}
