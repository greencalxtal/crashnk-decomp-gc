// REL unit .text 0x1E5598..0x1E55C4: calls four void functions in sequence.
// Near variant of fn_1_1FBAD4 (calls_three_void); 1 identical copy elsewhere
// in the REL (the callees differ, the shape does not).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" void fn_1_1E5604();
extern "C" void fn_1_1E69EC();
extern "C" void fn_1_1E6208();
extern "C" void fn_1_1E6F54();

extern "C" void fn_1_1E5598() {
    fn_1_1E5604();
    fn_1_1E69EC();
    fn_1_1E6208();
    fn_1_1E6F54();
}
