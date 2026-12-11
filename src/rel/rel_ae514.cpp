// REL unit .text 0xAE514..0xAE560 (inside auto/tu_ae3fc): tear down the three
// subsystem singletons.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
extern char* lbl_1_bss_B130;
extern char* lbl_1_bss_2B3D4;
extern char* lbl_1_bss_1ED2C;

void fn_1_36DD4(char* arg);
void fn_1_AB4F8(char* arg);
void fn_1_81EC4(char* arg);

void fn_1_AE514();
}

void fn_1_AE514() {
    fn_1_36DD4(lbl_1_bss_B130);
    fn_1_AB4F8(lbl_1_bss_2B3D4);
    fn_1_81EC4(lbl_1_bss_1ED2C);
}
