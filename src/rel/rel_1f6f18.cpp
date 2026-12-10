// REL unit .text 0x1F6F18..0x1F6F48: calls five initialization functions in
// order. Near variant of fn_1_1F6EE4 (one fewer call and a constant return).
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
void fn_1_1F7C8C(void);
void fn_1_1F7A1C(void);
void fn_1_1F752C(void);
void fn_1_1F6FE0(void);
void fn_1_1F811C(void);

void fn_1_1F6F18(void) {
    fn_1_1F7C8C();
    fn_1_1F7A1C();
    fn_1_1F752C();
    fn_1_1F6FE0();
    fn_1_1F811C();
}
}
