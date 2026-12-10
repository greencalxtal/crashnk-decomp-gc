// REL unit .text 0x440C..0x445C: varargs prologue; ignores its arguments and
// returns nothing. Near variant of fn_1_17ACD4 (varargs_prologue template),
// which returns -1.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" void fn_1_440C(int a, int b, int c, int d, int e, int f, int g,
                          int h, ...) {
}
