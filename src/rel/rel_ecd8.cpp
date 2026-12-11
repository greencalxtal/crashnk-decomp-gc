// REL unit .text 0xECD8..0xECE8 (inside auto/tu_00e768): 0x1770-iteration
// delay loop.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" void fn_1_ECD8();

void fn_1_ECD8() {
    int n = 0x1770;
    do {
    } while (--n != 0);
}
