// REL unit .text 0x188C60..0x188FE8: registers four named entries (lists of fields) on the list in r3,
// retail fn_1_188C60.
#include "rel/meta_reg.h"

extern "C" {
void* fn_800ADCB4(void*);
void* fn_800AEF70(void*);
void* fn_80072DC8(void*);
}

extern "C" void fn_1_188C60(void* list) {
    reg_entry(list, fn_800ADCB4(fn_8004E1C0()), 0xB0, 0x0);
    reg_entry(list, fn_800AEF70(fn_8004E1C0()), 0xBC, 0xC);
    reg_entry(list, fn_80072DC8(fn_8004E1C0()), 0x348, 0x1C);
    reg_entry(list, fn_80072DC8(fn_8004E1C0()), 0x358, 0x1E);
}
