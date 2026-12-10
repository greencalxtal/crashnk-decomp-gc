// REL unit .text 0xDF93C..0xDF97C: calls fn_1_CF99C with (self, a, b, 0x1f),
// stores the data label at +4 and returns self. Near variant of fn_1_C6800,
// which passes 0x2a.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" void fn_1_CF99C(void*, void*, void*, int);
extern char lbl_1_data_12510;

extern "C" void* fn_1_DF93C(void* arg0, void* arg1, void* arg2) {
    fn_1_CF99C(arg0, arg1, arg2, 0x1f);
    *(void**)((char*)arg0 + 4) = &lbl_1_data_12510;
    return arg0;
}
