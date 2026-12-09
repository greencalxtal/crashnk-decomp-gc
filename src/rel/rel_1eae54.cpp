// REL unit .text 0x1EAE54..0x1EAE60 (VV rendering: pointer clear).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
void fn_1_1EAE54(void** p) {
    *p = 0;
}
}
