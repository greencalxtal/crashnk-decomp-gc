// REL unit .text 0x22B080..0x22B0BC: calls eight functions in order.
// Distance-1 variant of calls_seven_void (fn_1_12C40 and friends).
//
// Names are local placeholders: only call targets are verified from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" void fn_1_22B270();
extern "C" void fn_1_22BFC0();
extern "C" void fn_1_22BAE0();
extern "C" void fn_1_22B7F8();
extern "C" void fn_1_22B598();
extern "C" void fn_1_22C45C();
extern "C" void fn_1_22C7BC();
extern "C" void fn_1_22CC40();

extern "C" void fn_1_22B080() {
    fn_1_22B270();
    fn_1_22BFC0();
    fn_1_22BAE0();
    fn_1_22B7F8();
    fn_1_22B598();
    fn_1_22C45C();
    fn_1_22C7BC();
    fn_1_22CC40();
}
