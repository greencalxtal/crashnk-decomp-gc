// REL unit .text 0x1FBAD4..0x1FBAFC: calls three void functions in sequence.
// Near variant of fn_1_12C1C (two calls); 4 identical copies elsewhere in the
// REL (the callees differ, the shape does not).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" void fn_1_1FC6DC();
extern "C" void fn_1_1FBF08();
extern "C" void fn_1_1FCA54();

extern "C" void fn_1_1FBAD4() {
    fn_1_1FC6DC();
    fn_1_1FBF08();
    fn_1_1FCA54();
}
