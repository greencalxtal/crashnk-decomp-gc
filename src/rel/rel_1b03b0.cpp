// REL unit .text 0x1B03B0..0x1B03E8 (fn_1_1B03B0): calls fn_80006FAC with
// the address of lbl_1_bss_4C62C, fn_1_E6C80, 4 and 0x20.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
void fn_80006FAC(void* ptr, void* fn, int a, int b);
void fn_1_E6C80();
extern char lbl_1_bss_4C62C;
}

extern "C" void fn_1_1B03B0() {
    fn_80006FAC(&lbl_1_bss_4C62C, (void*)fn_1_E6C80, 4, 0x20);
}
