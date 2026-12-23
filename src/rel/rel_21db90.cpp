// REL unit .text 0x21DB90..0x21DC1C: meta field registration (fn_1_21DB90).
// fn_80056B18 is called with r4 holding only the high half of
// lbl_1_data_31308 (retail reads an unset register; the callee takes the meta
// object alone).
#define VV_FIND_ONE_ARG // caller leaves r4 stale
#include "rel/vv_fire.h"

extern "C" {
extern FRt* lbl_1_bss_5E554;
extern char lbl_1_data_31308[];
void fn_80045A94(FField* f, int a);
}

extern "C" void fn_1_21DB90() {
    char* str = lbl_1_data_31308;
    FRt* m = lbl_1_bss_5E554;
    s32 idx = fn_80056B18(m);
    fn_800566BC(m, str + 0x388, 2);
    fn_80045A94((FField*)fn_80056674(m, idx), 0x14);
    fn_80056738(m, str + 0x3AC, str + 0x3B4, str + 0x3BC, idx);
}
