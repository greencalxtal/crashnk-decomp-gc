// REL unit .text 0x21D24..0x21D30: returns the float constant stored at
// lbl_1_rodata_14058. Near variant of fn_1_6C90C, which returns the address of
// a data label.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
extern float lbl_1_rodata_14058;

float fn_1_21D24(void) {
    return lbl_1_rodata_14058;
}
}
