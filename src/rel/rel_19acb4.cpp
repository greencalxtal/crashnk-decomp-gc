// REL unit .text 0x19ACB4..0x19ACCC (VV: two pointer clears).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
void fn_1_19ACB4(void** p) { *p = 0; }
void fn_1_19ACC0(void** p) { *p = 0; }
}
