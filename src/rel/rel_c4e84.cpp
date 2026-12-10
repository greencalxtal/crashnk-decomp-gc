// REL unit .text 0xC4E84..0xC4ED0: calls fn_1_C312C with 0x2E as the fourth
// argument, stores two data labels at +4 (the second wins) and returns the
// object. Near variant of fn_1_CA924.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" void fn_1_C312C(void*, int, int, int);
extern char lbl_1_data_11764;
extern char lbl_1_data_11778;

extern "C" void* fn_1_C4E84(void* arg0, int arg1, int arg2) {
    fn_1_C312C(arg0, arg1, arg2, 0x2E);
    *(void**)((char*)arg0 + 4) = &lbl_1_data_11764;
    *(void**)((char*)arg0 + 4) = &lbl_1_data_11778;
    return arg0;
}
