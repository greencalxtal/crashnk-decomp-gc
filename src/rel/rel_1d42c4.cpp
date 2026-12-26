// REL unit .text 0x1D42C4..0x1D430C (from tu_1d42c4).
//
// fn_1_1D42C4(void): if lbl_1_data_278F4 != -1: fn_1_103308(
//   *lbl_1_bss_43CDC); lbl_1_data_278F4 = -1. (Both globals are extern
//   objects owned by other units: this unit's carve is .text only.)
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef signed int s32;

extern "C" {
extern s32 lbl_1_data_278F4;
extern void* lbl_1_bss_43CDC;
void fn_1_103308(void* a, s32 arg);
}

extern "C" void fn_1_1D42C4(void) {
    s32 value = lbl_1_data_278F4;
    if (value != -1) {
        fn_1_103308(lbl_1_bss_43CDC, value);
        lbl_1_data_278F4 = -1;
    }
}
