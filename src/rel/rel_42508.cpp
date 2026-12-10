// REL unit .text 0x42508..0x42540: calls the variadic fn_1_13A2DC with the
// second and third arguments and the address of a data label. 2 more copies,
// each with its own data label (src/rel/twins/varargs_global_arg.tpl).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" char lbl_1_data_561C;
extern "C" void fn_1_13A2DC(void* a, void* b, ...);

extern "C" void fn_1_42508(void* a, void* b, void* c) {
    fn_1_13A2DC(b, c, &lbl_1_data_561C);
}
