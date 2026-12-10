// REL unit .text 0xC6800..0xC6840: calls fn_1_C312C with (self, a, b, 42),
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

extern "C" void fn_1_C312C(void*, void*, void*, int);
extern char lbl_1_data_11870;

extern "C" void* fn_1_C6800(void* arg0, void* arg1, void* arg2) {
    fn_1_C312C(arg0, arg1, arg2, 0x2a);
    *(void**)((char*)arg0 + 4) = &lbl_1_data_11870;
    return arg0;
}
