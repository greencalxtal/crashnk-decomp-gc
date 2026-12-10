// REL unit .text 0xF960..0xF990: calls fn_1_13A368 with the third argument,
// the address of a data label and the fourth argument. 2 more copies, each
// with its own data label (src/rel/twins/leaf_global_arg3.tpl).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" char lbl_1_data_201C;
extern "C" void fn_1_13A368(void* a, void* b, void* c);

extern "C" void fn_1_F960(void* a, void* b, void* c, void* d) {
    fn_1_13A368(c, &lbl_1_data_201C, d);
}
