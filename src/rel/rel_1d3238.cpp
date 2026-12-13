// REL unit .text 0x1D3238..0x1D32A8 (from tu_1d3238).
//
// fn_1_1D3238(void): fn_80006FAC(&lbl_1_bss_51950, &fn_1_1296C, 4, 0x10).
// fn_1_1D3270(void): fn_80006FAC(&lbl_1_bss_51904, &fn_1_1296C, 4, 0x10).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef signed int s32;

extern "C" {
extern char lbl_1_bss_51950[];
extern char lbl_1_bss_51904[];
void fn_1_1296C(void);
void fn_80006FAC(void* a, void* b, s32 c, s32 d);
}

extern "C" void fn_1_1D3238(void) {
    fn_80006FAC(lbl_1_bss_51950, (void*)&fn_1_1296C, 4, 0x10);
}

extern "C" void fn_1_1D3270(void) {
    fn_80006FAC(lbl_1_bss_51904, (void*)&fn_1_1296C, 4, 0x10);
}
