// REL unit .text 0x7134..0x7164: calls fn_1_72B4 on the pointer stored in the
// global at lbl_1_bss_E78 and returns 0. Near variant of fn_1_38ABC
// (rel/twins/t_038abc), which returns nothing.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" void fn_1_72B4(void* p);
extern char lbl_1_bss_E78;

extern "C" int fn_1_7134() {
    fn_1_72B4(*(void**)&lbl_1_bss_E78);
    return 0;
}
