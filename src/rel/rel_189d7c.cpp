// REL unit .text 0x189D7C..0x18A2AC: registers six named entries on the list in r3,
// retail fn_1_189D7C.
#include "rel/meta_reg.h"

extern "C" {
void* fn_8003A230(void*);
void* fn_800ADCB4(void*);
void* fn_80045AE0(void*);
}

extern "C" void fn_1_189D7C(void* list) {
    reg_entry(list, fn_8003A230(fn_8004E1C0()), 0x440, 0x0);
    reg_entry(list, fn_8003A230(fn_8004E1C0()), 0x44C, 0x4);
    reg_entry(list, fn_800ADCB4(fn_8004E1C0()), 0x45C, 0x8);
    reg_entry(list, fn_800ADCB4(fn_8004E1C0()), 0x468, 0x14);
    reg_entry(list, fn_800ADCB4(fn_8004E1C0()), 0x470, 0x20);
    reg_entry(list, fn_80045AE0(fn_8004E1C0()), 0x478, 0x2C);
}
