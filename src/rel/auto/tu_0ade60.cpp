// main_rel unit .text 0xADE60-0xADF10
// Module init: copies the float limits into the state block, then registers
// three global destructors (fn_1_ADFF8, fn_1_ADF84, fn_1_ADF10) with the
// per-object handles at +0x644, +0x758 and +0x7CC.
#include "global.h"

extern float __float_epsilon[];
extern float __float_max[];
extern float __float_min[];
extern u8 lbl_1_bss_2B9C8[];
extern "C" void __register_global_object(void*, void*, void*);
extern "C" void fn_1_ADFF8(void*);
extern "C" void fn_1_ADF84(void*);
extern "C" void fn_1_ADF10(void*);

extern "C" void fn_1_ADE60(void) {
    u8* g = lbl_1_bss_2B9C8;

    *(float*)(g + 0x41C) = *(float*)__float_epsilon;
    *(float*)(g + 0x420) = *(float*)__float_max;
    *(float*)(g + 0x424) = *(float*)__float_min;

    *(s32*)(g + 0x644) = 0;
    __register_global_object(g + 0x644, (void*)fn_1_ADFF8, g + 0x638);

    *(s32*)(g + 0x758) = 0;
    __register_global_object(g + 0x758, (void*)fn_1_ADF84, g + 0x74C);

    *(s32*)(g + 0x7CC) = 0;
    __register_global_object(g + 0x7CC, (void*)fn_1_ADF10, g + 0x7C0);
}
