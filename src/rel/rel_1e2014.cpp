// REL unit .text 0x1E2014..0x1E20F8: meta field registration.
#include "rel/vv_reg_55528.h"

extern "C" {
void fn_8003A1D4(void* f, float v);
void fn_80071A18(void* f, u32 tag);
void fn_80031D30(void* f, const char* name);
void fn_1_1E1C2C();
extern void* lbl_1_bss_557EC;
extern float lbl_1_rodata_17358;
extern float lbl_1_rodata_1735C;
}

#pragma opt_propagation off
extern "C" void fn_1_1E2014() {
    void* m = regSlot(&lbl_1_bss_557EC);
    char* str = lbl_1_data_292E0;
    s32 idx = fn_80056B18(m);
    fn_800566BC(m, str + 0x110, 4);
    fn_8003A1D4(fn_80056674(m, idx), lbl_1_rodata_17358);
    fn_80071A18(fn_80056674(m, idx + 1), 0x464F4E54); // 'FONT'
    u8* f = fn_80056674(m, idx + 2);
    fn_80031D30(f, str + 0x17C);
    *(void (**)())(f + 0x34) = fn_1_1E1C2C;
    fn_8003A1D4(fn_80056674(m, idx + 3), lbl_1_rodata_1735C);
    fn_80056738(m, str + 0x14C, str + 0x15C, str + 0x16C, idx);
}
