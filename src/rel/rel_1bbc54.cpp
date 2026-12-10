// REL unit .text 0x1BBC54..0x1BBC64: clears the global pointer at
// lbl_1_bss_4EB0C. Near variant of fn_1_1D8060, which stores -1.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
extern void* lbl_1_bss_4EB0C;

void fn_1_1BBC54(void) {
    lbl_1_bss_4EB0C = 0;
}
}
