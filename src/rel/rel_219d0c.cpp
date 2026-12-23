// main_rel unit .text 0x219D0C-0x219D90
// Meta field setup.
#include "rel/vv_sortable.h"

extern "C" {
extern void* lbl_1_bss_5D944;
void fn_1_219DB0();
void fn_80056B24(void (*fn)());
}

extern "C" void fn_1_219D0C() {
    char* str = lbl_1_data_30AB8;
    void* m = lbl_1_bss_5D944;
    s32 idx = fn_80056B18(m, str);
    fn_800566BC(m, str + 0x288, 1);
    fn_80056738(m, str + 0x2A0, str + 0x2A4, str + 0x2A8, idx);
    fn_80056B24(fn_1_219DB0);
}
