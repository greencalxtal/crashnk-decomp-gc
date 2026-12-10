// REL unit .text 0x4A448..0x4A48C: registers two callbacks with their tables
// through the registration helper. 2 more copies with other callbacks and
// tables (src/rel/twins/register_two_callbacks.tpl).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;

extern "C" void fn_1_4A48C();
extern "C" void fn_1_4A740();
extern "C" u8 lbl_1_data_9E4C[];
extern "C" u8 lbl_1_data_9E58[];
extern "C" void fn_1_1A0970(void (*callback)(), void* table);

extern "C" void fn_1_4A448() {
    fn_1_1A0970(fn_1_4A48C, lbl_1_data_9E4C);
    fn_1_1A0970(fn_1_4A740, lbl_1_data_9E58);
}
