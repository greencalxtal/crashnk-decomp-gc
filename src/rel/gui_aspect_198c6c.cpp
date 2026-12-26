// REL unit .text 0x198C6C..0x198CAC: registers a component with the second GUI
// aspect singleton. Names are placeholders: only symbols and callees are
// verified from the retail code.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" void fn_1_198EE0();
extern "C" void* fn_800561D8(void* a, void* b);
extern "C" void* lbl_1_bss_4AA0C;

extern "C" void* fn_1_198C6C(void* p) {
    fn_1_198EE0();
    return fn_800561D8(lbl_1_bss_4AA0C, p);
}
