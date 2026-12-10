// REL unit .text 0xE0A84..0xE0AC8: calls fn_1_E079C with (self, a, 8, 0),
// stores the data label at +4 and returns self. Near variant of fn_1_A0E40,
// which calls a one-argument function.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" void fn_1_E079C(void*, void*, int, int);
extern char lbl_1_data_125FC;

extern "C" void* fn_1_E0A84(void* arg0, void* arg1) {
    fn_1_E079C(arg0, arg1, 8, 0);
    *(void**)((char*)arg0 + 4) = &lbl_1_data_125FC;
    return arg0;
}
