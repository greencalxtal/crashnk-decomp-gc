// REL unit .text 0x1169C0..0x116A00 (auto/tu_1169c0): releases the two
// subsystems that hang off the global at lbl_1_bss_53058, then returns 1.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
extern void* lbl_1_bss_53058;
void fn_1_1D47A0(void*);
void fn_1_1D477C(void*);
}

extern "C" int fn_1_1169C0(void) {
    fn_1_1D47A0(lbl_1_bss_53058);
    fn_1_1D477C(lbl_1_bss_53058);
    return 1;
}
