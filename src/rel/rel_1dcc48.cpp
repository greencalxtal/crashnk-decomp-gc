// REL unit .text 0x1DCC48..0x1DCE4C (VV rendering: vvWRippleStorage meta field registration).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#include "rel/vv_particle.h"

extern "C" {
extern void* lbl_1_bss_549F8;
extern u32 lbl_80233B44;
extern u32 lbl_1_bss_58950;
extern char lbl_1_data_28680[];
extern const float lbl_1_rodata_17310;
void fn_8003A1D4(void* field, float value);
void fn_8006D7D4();

#pragma opt_propagation off
void fn_1_1DCC48(void) {
    char* str = lbl_1_data_28680;
    void* m = lbl_1_bss_549F8;
    s32 idx = fn_80056B18(m, str);
    fn_800566BC(m, str + 0x1C, 0xD);
    u8* f;
    fn_8003A1D4(fn_80056674(m, idx), lbl_1_rodata_17310);
    fn_8003A1D4(fn_80056674(m, idx + 1), lbl_1_rodata_17310);
    fn_8003A1D4(fn_80056674(m, idx + 2), lbl_1_rodata_17310);
    fn_8003A1D4(fn_80056674(m, idx + 3), lbl_1_rodata_17310);
    fn_8003A1D4(fn_80056674(m, idx + 4), lbl_1_rodata_17310);
    fn_8003A1D4(fn_80056674(m, idx + 5), lbl_1_rodata_17310);
    fn_8003A1D4(fn_80056674(m, idx + 6), lbl_1_rodata_17310);
    f = fn_80056674(m, idx + 8);
    if (lbl_80233B44 == 0) fn_8006D7D4();
    *(u32*)(f + 0x3C) = lbl_80233B44;
    f = fn_80056674(m, idx + 9);
    *(unsigned short*)(f + 0x14) = 8;
    f[0x26] = 0;
    f = fn_80056674(m, idx + 10);
    *(unsigned short*)(f + 0x14) = 8;
    f[0x26] = 0;
    f = fn_80056674(m, idx + 11);
    if (lbl_1_bss_58950 == 0) lbl_1_bss_58950 = fn_800575B0(lbl_802329D0->f34);
    *(u32*)(f + 0x38) = lbl_1_bss_58950;
    f[0x3C] = 0;
    f = fn_80056674(m, idx + 12);
    fn_8003A1D4(f, lbl_1_rodata_17310);
    f[0x26] = 0;
    fn_80056738(m, str + 0xF0, str + 0x124, str + 0x158, idx);
}
}
