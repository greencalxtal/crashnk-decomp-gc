// REL unit .text 0xD2F08..0xD2F48: calls fn_1_CF99C with (self, a, b, 0x1b),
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
extern char lbl_1_data_11FAC;

extern "C" void* fn_1_D2F08(void* arg0, void* arg1, void* arg2) {
    fn_1_CF99C(arg0, arg1, arg2, 0x1b);
    *(void**)((char*)arg0 + 4) = &lbl_1_data_11FAC;
    return arg0;
}
